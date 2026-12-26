#!/usr/bin/env python3
r"""全量符号感知比对器（对应 Cirno Labs decomp-tools 的 compare.py 角色）。

与既有门槛脚本的分工（不修改任何既有门槛脚本）：

  - check_bytes.py 是 P1 门槛：逐 //@witness 声明编译并判定 MATCH/DIFF，
    用 function_extent 截断目标、忽略重定位占位。
  - 本脚本是 COFF 符号表 + 重定位级比对，移植 Cirno Labs compare.py 的
    核心思想：函数边界取 COFF 符号表的下一个非 label 符号（而非手写长度），
    已知符号的重定位位移填成真实地址后再与原版 .text 比对，未知重定位屏蔽，
    匿名数据（字符串字面量 / 浮点常量）按目标数据内容单独比对。

用法：
  python tools/compare.py                          # 全量 OK/DIFF 与统计
  python tools/compare.py --json OUT.json          # 同时写机器可读结果
  python tools/compare.py 0x004312A0 ...           # 额外打印反汇编 diff

符号来源：//@witness 声明 + 全局变量名中的地址编码（g_4D7AF4）。
"""

import argparse
import difflib
import json
import os
import re
import struct
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pe_common
import check_bytes as CB
import check_witness as CW

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LABEL = 6                # IMAGE_SYM_CLASS_LABEL
UNINITIALIZED = 0x80     # IMAGE_SCN_CNT_UNINITIALIZED_DATA
CODE = 0x20              # IMAGE_SCN_CNT_CODE
REL32 = 0x0004           # IMAGE_REL_I386_REL32
DIR32 = 0x0006           # IMAGE_REL_I386_DIR32


def _load_check_bytes_tables():
    """从 check_bytes.main 的局部表提取按地址的 flags / 编译器覆盖。

    check_bytes.py 将这些表定义在 main() 内部，且 AGENTS.md §12 禁止改动
    门槛脚本；这里通过 AST 读取字面量，保证与 P1 使用同一份事实源。
    """
    import ast
    path = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'check_bytes.py')
    tree = ast.parse(open(path, encoding='utf-8').read())
    tables = {'FLAG_OVERRIDES': {}, 'COMPILER_OVERRIDES': {}}
    for node in ast.walk(tree):
        if isinstance(node, ast.FunctionDef) and node.name == 'main':
            for stmt in node.body:
                if isinstance(stmt, ast.Assign) and len(stmt.targets) == 1:
                    tgt = stmt.targets[0]
                    if isinstance(tgt, ast.Name) and tgt.id in tables:
                        tables[tgt.id] = ast.literal_eval(stmt.value)
    return tables['FLAG_OVERRIDES'], tables['COMPILER_OVERRIDES']


FLAG_OVERRIDES, COMPILER_OVERRIDES = _load_check_bytes_tables()


def read_witnesses(root):
    """addr -> {file, line, kind, name}。"""
    decls = CW.parse_witnesses(os.path.join(root, 'src'))
    out = {}
    for addr, items in decls.items():
        if addr.startswith('<file:'):
            continue
        item = next((it for it in items if it['kind'] == 'func'), None)
        if item is None:
            continue
        with open(item['file'], encoding='utf-8', errors='replace') as fh:
            lines = fh.read().split('\n')
        out[addr] = dict(item, name=func_name_after(lines, item['line'] - 1))
    return out


def func_name_after(lines, marker_idx):
    """从 witness 标记行往下找函数定义，返回限定名（Class::name）。"""
    for j in range(marker_idx + 1, min(marker_idx + 20, len(lines))):
        s = lines[j].strip()
        if not s or s.startswith('//') or '(' not in s:
            continue
        head = s.split('(', 1)[0]
        m_q = re.search(r'([A-Za-z_]\w*)\s*::\s*([A-Za-z_]\w*)\s*$', head)
        if m_q:
            return m_q.group(1) + '::' + m_q.group(2)
        ids = [x for x in re.findall(r'[A-Za-z_]\w*', head)
               if not x.startswith('__')]
        if ids:
            return ids[-1]
    return None


def name_to_address(witnesses):
    """函数名 -> 原版地址（供重定位解析）。

    只收「完整名字」，不把 Class::method 拆成裸 method 别名：
    匿名命名空间里的同名局部成员函数（如 CallManager::call1）绝不能
    误解析成另一个 TU 的 MemberCaller::call1。
    """
    m = {}
    for addr, it in witnesses.items():
        if it.get('name'):
            m[it['name']] = int(addr, 16)
    return m


def extract_function(lines, fn_name):
    """从定义行起做花括号配平，取出单个函数文本。"""
    def is_def(ln):
        if not re.search(r'\b' + re.escape(fn_name) + r'\s*\(', ln):
            return False
        if fn_name in ln and ln.split(fn_name)[0].lstrip().startswith('//'):
            return False
        return not ln.strip().endswith(';')
    idx = next((j for j, ln in enumerate(lines) if is_def(ln)), None)
    if idx is None:
        return None
    depth, started, body = 0, False, []
    for j in range(idx, len(lines)):
        ln = lines[j]
        body.append(ln)
        depth += ln.count('{') - ln.count('}')
        if '{' in ln:
            started = True
        if started and depth == 0:
            break
    return '\n'.join(body)


def build_tu(root, src_name, fn_name, lines, hpp_text):
    """复刻 check_bytes 的翻译单元组装（包含/前缀/namespace 包裹）。"""
    prefix = ''
    if hpp_text:
        for ln in hpp_text.split('\n'):
            s = ln.strip()
            if s.startswith('constexpr') or s.startswith('static const') or (s.startswith('extern ') and s.endswith(';')):
                prefix += ln + '\n'
    depth, in_anon, anon = 0, False, []
    for ln in lines:
        s = ln.strip()
        if not in_anon and s.startswith('namespace {') and s.endswith('{'):
            in_anon, depth = True, 1
            anon.append(ln)
            continue
        if in_anon:
            anon.append(ln)
            depth += ln.count('{') - ln.count('}')
            if depth == 0:
                in_anon = False
    prefix += '\n'.join(anon) + '\n'
    for ln in lines:
        s = ln.strip()
        if s.startswith('extern "C"') and s.endswith(';') and '{' not in s:
            prefix += ln + '\n'
    func_text = extract_function(lines, fn_name)
    if func_text is None:
        return None
    body = prefix + '\n' + func_text
    sys_includes = [ln for ln in lines if ln.strip().startswith('#include <')]
    if hpp_text:
        for ln in hpp_text.split('\n'):
            if ln.strip().startswith('#include <') and ln not in sys_includes:
                sys_includes.append(ln)
    body = '\n'.join(ln for ln in body.split('\n')
                     if not ln.strip().startswith('#include')
                     and not ln.strip().startswith('#pragma')
                     and '//@witness' not in ln)
    # 与 check_bytes 一致：成员函数或 hpp 定义了所需类型时都要带头文件声明。
    # 判据只看函数定义行是否为 Class::name(，不能扫整个函数体（命名空间误判）。
    is_member = re.search(r'\b[A-Za-z_]\w*::[A-Za-z_]\w*\s*\(', func_text.split('\n')[0]) is not None
    def _prefer_hpp(body_text, hpp):
        # 若 hpp 里有本函数所需的 struct/类型声明（至少含 struct/class/typedef），
        # 则带头声明与 extern 声明，避免 C2653/C2065。
        return (is_member or any(k in hpp for k in ('struct ', 'class ', 'typedef ', 'namespace ')))
    if _prefer_hpp(body, hpp_text) and hpp_text:
        for ln in hpp_text.split('\n'):
            if ln.strip().startswith('#include <') and ln not in sys_includes:
                sys_includes.append(ln)
        decl_lines = [ln for ln in hpp_text.split('\n')
                      if not ln.strip().startswith('#pragma') and not ln.strip().startswith('#include')]
        ns_chain = CB.hpp_namespace_chain(hpp_text)
        if ns_chain:
            wrapped = ''.join('namespace %s {\n' % n for n in ns_chain) + func_text + '\n' + ''.join('}\n' for _ in ns_chain)
        else:
            wrapped = func_text
        prefix_part = body.split(func_text, 1)[0] if func_text in body else ''
        body = '\n'.join(decl_lines) + '\n' + prefix_part + wrapped
    if sys_includes:
        body = '\n'.join(sys_includes) + '\n' + body
    return body


def parse_coff_object(path):
    """解析 COFF .obj：返回 {'sections': [...], 'symbols': [...]}。"""
    raw = open(path, 'rb').read()
    _m, nsec, _tds, symptr, nsym, optsz, _ch = struct.unpack_from('<HHIIIHH', raw, 0)
    strtab_off = symptr + nsym * 18
    off = 20 + optsz
    sections = []
    for _ in range(nsec):
        s = raw[off:off + 40]
        if len(s) < 40:
            break
        nb = s[0:8]
        if nb.startswith(b'/'):
            try:
                noff = int(nb[1:].rstrip(b'\0'))
                end = raw.index(b'\0', strtab_off + noff)
                name = raw[strtab_off + noff:end].decode('ascii', 'replace')
            except Exception:
                name = '?'
        else:
            name = nb.rstrip(b'\0').decode('ascii', 'replace')
        vsize, vaddr, rawsize, rawptr, relptr, _lnp, nrel, _nln, flags = struct.unpack_from('<IIIIIIHHI', s, 8)
        relocs = []
        for k in range(nrel):
            ro = relptr + k * 10
            if ro + 10 <= len(raw):
                relocs.append(struct.unpack_from('<IIH', raw, ro))
        sections.append({'name': name, 'vsize': vsize, 'vaddr': vaddr,
                         'rawsize': rawsize, 'data': raw[rawptr:rawptr + rawsize] if rawsize else b'',
                         'relocs': relocs, 'flags': flags})
        off += 40
    symbols = []
    for k in range(nsym):
        so = symptr + k * 18
        nb = raw[so:so + 8]
        value, section, typ, storage, naux = struct.unpack_from('<IhHBB', raw, so + 8)
        if nb[:4] == b'\0\0\0\0':
            noff = struct.unpack_from('<I', nb, 4)[0]
            end = raw.index(b'\0', strtab_off + noff)
            name = raw[strtab_off + noff:end].decode('ascii', 'replace')
        else:
            name = nb.rstrip(b'\0').decode('ascii', 'replace')
        symbols.append({'name': name, 'value': value, 'section': section,
                        'type': typ, 'storage': storage, 'naux': naux})
    return {'sections': sections, 'symbols': symbols}


def function_boundary(obj, sym):
    """函数结束偏移：下一个非 label 符号（跳过内部标签与跳转表）。"""
    sec = obj['sections'][sym['section'] - 1]
    symbols = obj['symbols']
    relocated = {off for off, _, _ in sec['relocs']}
    tables = {symbols[i]['name'] for off, i, _ in sec['relocs']
              if sym['value'] <= off and symbols[i]['section'] == sym['section']
              and symbols[i]['value'] > off and symbols[i]['value'] in relocated}
    starts = sorted(s['value'] for s in symbols
                    if s and s['section'] == sym['section'] and s['value'] > sym['value']
                    and s['storage'] != LABEL
                    and (not s['name'].startswith('$') or s['name'] in tables))
    return starts[0] if starts else len(sec['data'])


def target_data(obj, target, addend):
    """匿名数据（字符串字面量 / 浮点常量）：返回 (bytes, mask) 或 None。"""
    sec = obj['sections'][target['section'] - 1]
    if sec['flags'] & (CODE | UNINITIALIZED):
        return None
    start = target['value'] + addend
    ends = [s['value'] for s in obj['symbols']
            if s and s['section'] == target['section'] and s['value'] > start]
    end = min(ends) if ends else len(sec['data'])
    if '$SG' in target['name']:
        nul = sec['data'].find(b'\0', start)
        if nul >= 0:
            end = min(end, nul + 1)
    elif '__real@' in target['name']:
        try:
            end = min(end, start + len(target['name'].split('__real@')[-1]) // 2)
        except ValueError:
            pass
    if end <= start:
        return None
    mask = bytearray(end - start)
    for off, _, _ in sec['relocs']:
        for i in range(off, off + 4):
            if start <= i < end:
                mask[i - start] = 1
    return sec['data'][start:end], bytes(mask)


def resolve_target_addr(name, addr_map):
    """已知函数名 / 地址编码全局变量名 -> 原版地址。

    MSVC 的浮点常量符号 (__real@40490fdb)、字符串字面量 ($SG...) 名字里
    也含十六进制位，但不是原版地址编码，必须排除，交给匿名数据比对。
    """
    if '__real@' in name or '$SG' in name or name.startswith('??_C@'):
        return None
    if name in addr_map:
        return addr_map[name]
    # MSVC C++ 修饰名：?apply@DispatchModeThree112@@QAEXXZ -> apply
    if name.startswith('?'):
        base = name[1:].split('@', 1)[0]
        if base in addr_map:
            return addr_map[base]
        for full, addr in addr_map.items():
            if '::' in full and name.startswith('?' + full.split('::')[-1] + '@') and full.split('::')[0] in name:
                return addr
    # C 修饰名（_func 或裸 func）
    if name.lstrip('_') in addr_map:
        return addr_map[name.lstrip('_')]
    # 内部 linkage 的 C++ 修饰名带匿名命名空间标签：?create_handle@?A0x...@@YAXXZ
    if name.startswith('?'):
        parts = name.split('@')
        if len(parts) >= 2 and parts[1].startswith('?A0x'):
            base = parts[0][1:]
            for full, addr in addr_map.items():
                if full.split('::')[-1] == base:
                    return addr
    m = re.search(r'(?:^|_|@)([0-9a-fA-F]{6,8})$', name)
    if m:
        return int(m.group(1), 16)
    return None


def find_function_symbol(coff, fn):
    """按名字 / MSVC 修饰名找 COFF 函数定义符号。"""
    # 选代码节（IMAGE_SCN_CNT_CODE）里第一个外部函数定义；
    # 浮点常量 (__real@...) 落在 .rdata 段，不能当函数。
    code_secs = {i + 1 for i, s in enumerate(coff['sections'])
                 if s['flags'] & CODE and s['data']}
    defs = [s for s in coff['symbols']
            if s['section'] in code_secs and s['storage'] == 2]
    leaf = fn.split('::')[-1]
    for s in coff['symbols']:
        if s['section'] not in code_secs:
            continue
        n = s['name']
        if n == fn or n.endswith('::' + fn) or (n.startswith('?' + leaf + '@') and ('@' + fn.split('::')[0] + '@@') in n):
            return s
    # 单函数 TU：若代码节只有 1 个外部函数定义，它就是目标函数。
    if len(defs) == 1:
        return defs[0]
    for s in defs:
        if leaf in s['name']:
            return s
    return None


def disasm(code, addr):
    cs = pe_common.make_disassembler()
    return [('%s\t%s %s' % (i.bytes.hex(' '), i.mnemonic, i.op_str)).rstrip()
            for i in cs.disasm(code, addr)]


def data_diffs(sections, image_base, orig, data):
    out = []
    for pos, addend, ours, mask in data:
        if pos + 4 > len(orig):
            continue
        at = int.from_bytes(orig[pos:pos + 4], 'little')
        theirs = b''
        for s in sections.values():
            lo = image_base + s['va']
            if lo <= at < lo + len(s['data']):
                theirs = s['data'][at - lo:at - lo + len(ours)]
                break
        bad = [i for i, (a, m) in enumerate(zip(ours, mask))
               if not m and (i >= len(theirs) or a != theirs[i])]
        if bad:
            out.append((pos, at, bad[0], ours, theirs))
    return out


def main():
    ap = argparse.ArgumentParser(description='symbol-aware full comparison')
    ap.add_argument('--root', default=ROOT)
    ap.add_argument('--exe', default=None)
    ap.add_argument('--json', default=None)
    ap.add_argument('show', nargs='*', help='addresses to show disassembly diffs for')
    args = ap.parse_args()

    root = os.path.abspath(args.root)
    exe = pe_common.find_exe(root, args.exe)
    if not exe:
        print('[FAIL] 找不到原版 th185.exe')
        return 2
    _pe, sections = pe_common.load_pe(exe)
    image_base = _pe.OPTIONAL_HEADER.ImageBase
    md = pe_common.make_disassembler()
    insns = pe_common.scan_text(sections, image_base, md)

    witnesses = read_witnesses(root)
    addr_map = name_to_address(witnesses)
    hpp_cache = {}
    results = []

    for addr_str in sorted(witnesses, key=lambda a: int(a, 16)):
        it = witnesses[addr_str]
        va = int(addr_str, 16)
        src_name = os.path.basename(it['file'])
        fn = it.get('name')
        if not fn or not src_name.endswith('.cpp'):
            continue
        lo, hi = CW.function_extent(addr_str, insns)
        if lo is None:
            results.append({'addr': addr_str, 'status': 'NO_EXTENT'})
            continue
        orig = CB.original_bytes(sections, image_base, lo, hi - lo)
        with open(it['file'], encoding='utf-8', errors='replace') as fh:
            lines = fh.read().split('\n')
        hpp_path = os.path.join(root, 'include', src_name.replace('.cpp', '.hpp'))
        if hpp_path not in hpp_cache:
            hpp_cache[hpp_path] = CB.expand_project_includes(
                open(hpp_path, encoding='utf-8', errors='replace').read(),
                os.path.join(root, 'include')) if os.path.isfile(hpp_path) else ''
        body = build_tu(root, src_name, fn, lines, hpp_cache[hpp_path])
        if not body:
            results.append({'addr': addr_str, 'status': 'NO_FUNCTION'})
            continue
        extra = FLAG_OVERRIDES.get(addr_str)
        use_flags = extra.split() if extra else ['/MT', '/O2', '/GS-', '/Oy-']
        with tempfile.TemporaryDirectory() as td:
            alt = COMPILER_OVERRIDES.get(addr_str)
            if alt:
                cl, bindir, incs, lib = CB._alt_env(alt)
                obj, err = CB._compile_with(body, use_flags, td, cl, bindir, incs, lib)
            else:
                obj, err = CB.compile_cpp(body, use_flags, td)
            if not obj:
                results.append({'addr': addr_str, 'status': 'COMPILE_ERROR', 'error': err[:300]})
                continue
            coff = parse_coff_object(obj)
        sym = find_function_symbol(coff, fn)
        if sym is None:
            results.append({'addr': addr_str, 'status': 'NO_SYMBOL', 'name': fn})
            continue
        sec = coff['sections'][sym['section'] - 1]
        end = function_boundary(coff, sym)
        code = bytearray(sec['data'][sym['value']:end])
        # 本 TU 专属符号表：以完整修饰名为键，避免不同 TU 的同名局部函数
        # （如匿名命名空间里的 call1）互相覆盖地址。
        local_map = {
            s['name']: va + s['value'] - sym['value']
            for s in coff['symbols']
            if s['section'] == sym['section'] and s['storage'] == 2 and s['type'] & 0x20
        }
        mask = bytearray(len(code))
        data = []
        for off, sidx, typ in sec['relocs']:
            if not sym['value'] <= off < end:
                continue
            pos = off - sym['value']
            target = coff['symbols'][sidx]
            # 未知符号的重定位按 4 字节屏蔽（与 check_bytes.parse_coff_relocs 一致）；
            # 同时只在有确切地址映射时才填真实位移，避免猜错地址伪装成 DIFF。
            # 对本 TU 内未知的符号，一律按 4 字节屏蔽（与 check_bytes 一致）。
            to = local_map.get(target['name'])
            if to is None:
                to = resolve_target_addr(target['name'], addr_map)
            if to is None and typ == REL32 and target['name'].startswith('?' + fn.split('::')[-1] + '@'):
                to = va
            if to is None and target['name'] == '' and target['section'] == sym['section']:
                to = va + target['value'] - sym['value']
            if to is None and target['section'] == sym['section'] and (target['type'] & 0x20):
                to = va + target['value'] - sym['value']
            if to is None:
                mask[pos:pos + 4] = b'\1' * 4
                if typ == DIR32 and target['section'] > 0:
                    addend = int.from_bytes(code[pos:pos + 4], 'little')
                    found = target_data(coff, target, addend)
                    if found:
                        data.append((pos, addend) + found)
                continue
            # 已知 symbol 的 REL32（IMAGE_REL_I386_REL32）在 .obj 里是占位
            # 位移，链接器才填真实值；用已解析的 to 重建相对位移。
            addend = int.from_bytes(code[pos:pos + 4], 'little')
            value = to + addend - (va + pos + 4 if typ == REL32 else 0)
            code[pos:pos + 4] = (value & 0xFFFFFFFF).to_bytes(4, 'little')
            # DIR32 绝对地址已重建；REL32 若属于外部函数则真实位移不等于
            # 占位值，统一屏蔽这 4 字节（与 check_bytes.parse_coff_relocs 一致）。
            if typ != DIR32:
                mask[pos:pos + 4] = b'\1' * 4
        while len(code) > len(orig or b'') and code[-1] in (0x90, 0xCC):
            code.pop()
        orig = CB.original_bytes(sections, image_base, va, len(code))
        same = (orig is not None and len(code) == len(orig)
                and all(m or a == b for a, b, m in zip(code, orig, mask)))
        ddiffs = data_diffs(sections, image_base, orig, data) if same and orig else []
        ok = same and not ddiffs
        entry = {'addr': addr_str, 'name': fn, 'status': 'OK' if ok else 'DIFF',
                 'orig_len': len(orig or b''), 'ours_len': len(code),
                 'relocs': len(code) - mask.count(0), 'data_diffs': len(ddiffs)}
        results.append(entry)
        print('%-5s %s %5d/%-5d %s%s' % (
            'OK' if ok else 'DIFF', addr_str, entry['orig_len'], len(code), fn,
            (' [DATA %d]' % len(ddiffs)) if ddiffs else ''))
        if addr_str in args.show and orig is not None:
            shown = bytes(b if m and i < len(orig) else a
                          for i, (a, m, b) in enumerate(zip(code, mask, orig + bytes(len(code)))))
            for line in difflib.unified_diff(disasm(orig, va), disasm(shown, va),
                                             fromfile='original', tofile='compiled', lineterm=''):
                print('  ' + line)

    n_ok = sum(1 for r in results if r['status'] == 'OK')
    print('%d/%d functions match' % (n_ok, len(results)))
    if args.json:
        with open(args.json, 'w', encoding='utf-8') as fh:
            json.dump({'matched': n_ok, 'total': len(results), 'results': results},
                      fh, indent=2, ensure_ascii=False)
    return 0 if n_ok == len(results) and results else 1


if __name__ == '__main__':
    sys.exit(main())
