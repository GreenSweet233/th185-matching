#!/usr/bin/env python3
"""G5 安全扰动执行器（注释 / 格式 / 局部变量重命名 / 字面量换 constexpr）。

把 src/ 与 include/ 复制到临时目录，同时对副本施加四类安全扰动，然后用
tools/check_bytes.py --root <副本> 重新编译全部 witness，要求 .text 逐字节不变。

2026-12-27（AGENTS.md 附录 C 交叉验证）：
- 位置全部来自 clang AST 的 UTF-8 字节偏移（源文件含中文注释，不能用字符偏移）。
- 局部变量：只改函数体内的 VarDecl 与对应 DeclRefExpr；FIELD_AT / ZUN_ASM_* 宏参数
  与 src/Trivial.cpp 不参与改名，避免宏/内联 asm 的名字引用失配。
- 字面量：在每个函数体开头插入 `constexpr auto g5_lit_N = <原字面量>;` 并替换函数体
  内的 IntegerLiteral/FloatingLiteral；call_with_eight（0x0048FD03，/Os 覆盖）不做
  字面量替换——实测局部 constexpr 在 /Os 下会改变 codegen（多出栈槽），其余扰动保留。
- 注释/格式：所有 .cpp/.hpp 顶部加注释、缩进 4 空格→tab、去行尾空白。

不改动仓库文件；失败时返回 diff 摘要供门禁报告。
"""

import json
import os
import re
import shutil
import subprocess
import sys
import tempfile

FN_KINDS = {"FunctionDecl", "CXXMethodDecl", "CXXConstructorDecl",
            "CXXDestructorDecl", "CXXConversionDecl"}
LIT_KINDS = {"IntegerLiteral", "FloatingLiteral"}
LITERAL_SKIP_FUNCTIONS = {"call_with_eight"}
LOCAL_SKIP_FILES = {"src/Trivial.cpp"}


def _clang_ast(clang, cpp_path, root):
    cmd = [clang, "-x", "c++", "-std=c++17", "-fsyntax-only",
           "-Xclang", "-ast-dump=json", "-I", os.path.join(root, "include"),
           "-I", os.path.join(root, "src"), cpp_path]
    try:
        p = subprocess.run(cmd, capture_output=True, text=True,
                           encoding="utf-8", errors="replace", timeout=120)
    except (subprocess.TimeoutExpired, OSError):
        return None
    if "error:" in (p.stderr or "") or not p.stdout.strip():
        return None
    try:
        return json.loads(p.stdout)
    except json.JSONDecodeError:
        return None


def _pos_in_main(pos, main_base):
    if not isinstance(pos, dict):
        return True
    if pos.get("includedFrom"):
        return False
    f = pos.get("file")
    if f and os.path.basename(f).lower() != main_base:
        return False
    exp = pos.get("expansionLoc")
    if isinstance(exp, dict):
        if exp.get("includedFrom"):
            return False
        ef = exp.get("file")
        if ef and os.path.basename(ef).lower() != main_base:
            return False
    return True


def _node_in_main(node, main_base):
    rng = node.get("range") or {}
    begin = rng.get("begin") or {}
    if begin:
        return _pos_in_main(begin, main_base)
    return _pos_in_main(node.get("loc") or {}, main_base)


def _collect_lits(node, out, raw, main_base):
    if not isinstance(node, dict):
        return
    if not _node_in_main(node, main_base):
        return
    if node.get("kind") in LIT_KINDS:
        rng = node.get("range") or {}
        b = rng.get("begin") or {}
        off = b.get("offset")
        tok = b.get("tokLen")
        if off is not None and tok and off + tok <= len(raw):
            tb = raw[off:off + tok]
            if tb and (tb[0:1].isdigit() or tb.startswith(b".")):
                out.append((off, tok, tb))
        return
    for ch in node.get("inner") or []:
        _collect_lits(ch, out, raw, main_base)


def perturb_cpp(text, cpp_path, root, rel, clang, do_locals=True):
    """返回 (扰动后文本, stats)。stats: locals / lits / ast_ok。"""
    raw = text.encode("utf-8")
    tree = _clang_ast(clang, cpp_path, root)
    stats = {"locals": 0, "lits": 0, "ast_ok": tree is not None}
    if tree is None:
        return text, stats

    locals_by_id = {}
    refs_by_id = {}
    func_lits = []
    main_base = os.path.basename(cpp_path).lower()

    def walk(node, depth):
        if not isinstance(node, dict):
            return
        if not _node_in_main(node, main_base):
            return
        kind = node.get("kind")
        if kind in FN_KINDS:
            depth += 1
            fname = node.get("name") or ""
            body = None
            for ch in node.get("inner") or []:
                if isinstance(ch, dict) and ch.get("kind") == "CompoundStmt":
                    body = ch
                    break
            if body is not None and fname not in LITERAL_SKIP_FUNCTIONS:
                brng = (body.get("range") or {}).get("begin") or {}
                boff = brng.get("offset")
                if boff is not None and boff < len(raw) and raw[boff:boff + 1] == b"{":
                    lits = []
                    _collect_lits(body, lits, raw, main_base)
                    if lits:
                        func_lits.append((boff, lits))
        nid = node.get("id")
        if kind == "VarDecl" and depth > 0 and not node.get("isImplicit"):
            name = node.get("name")
            loc = node.get("loc") or {}
            off = loc.get("offset")
            tok = loc.get("tokLen")
            if name and off is not None and tok == len(name):
                nb = name.encode("utf-8")
                if off + len(nb) <= len(raw) and raw[off:off + len(nb)] == nb:
                    locals_by_id[nid] = (name, off)
        if kind == "DeclRefExpr" and depth > 0:
            ref = node.get("referencedDecl") or {}
            rid = ref.get("id")
            if rid in locals_by_id:
                rng = node.get("range") or {}
                b = rng.get("begin") or {}
                off = b.get("offset")
                tok = b.get("tokLen")
                if off is not None and tok:
                    refs_by_id.setdefault(rid, []).append((off, tok))
        for ch in node.get("inner") or []:
            walk(ch, depth)

    walk(tree, 0)

    ops = []
    if do_locals:
        protected = set()
        for m in re.finditer(r"(?:ZUN_ASM_\w+|FIELD_AT)\s*\(([^)]*)\)", text):
            for tok in re.finditer(r"[A-Za-z_]\w*", m.group(1)):
                protected.add(tok.group(0))
        for rid, (name, off) in locals_by_id.items():
            if name in protected:
                continue
            nb = name.encode("utf-8")
            if off + len(nb) > len(raw) or raw[off:off + len(nb)] != nb:
                continue
            ops.append((off, off + len(nb), b"g5_" + nb))
            stats["locals"] += 1
            for (roff, rtok) in refs_by_id.get(rid, []):
                if roff + len(nb) <= len(raw) and raw[roff:roff + len(nb)] == nb:
                    ops.append((roff, roff + len(nb), b"g5_" + nb))

    idx = 0
    for boff, lits in func_lits:
        decls = []
        seen = set()
        for (off, tok, tb) in lits:
            if (off, tok) in seen:
                continue
            seen.add((off, tok))
            name = ("g5_lit_%d" % idx).encode("ascii")
            idx += 1
            # 换行后插入：保持函数定义行以 '{' 结尾，避免 check_bytes 的定义行定位把
            # 定义误判为以 ';' 结尾的调用语句。
            decls.append(b"\n constexpr auto " + name + b" = " + tb + b";")
            ops.append((off, off + tok, name))
            stats["lits"] += 1
        if decls:
            ops.append((boff + 1, boff + 1, b"".join(decls)))

    if not ops:
        return text, stats
    ops.sort(key=lambda x: (x[0], x[1]))
    out = bytearray()
    cur = 0
    for s, e, rep in ops:
        if s < cur:
            continue
        out.extend(raw[cur:s])
        out.extend(rep)
        cur = e
    out.extend(raw[cur:])
    return out.decode("utf-8"), stats


def perturb_format(text):
    out = []
    for ln in text.split("\n"):
        m = re.match(r"^( +)", ln)
        if m:
            n = len(m.group(1))
            ln = "\t" * (n // 4) + " " * (n % 4) + ln[n:]
        if not ln.endswith("\\"):
            ln = ln.rstrip(" \t")
        out.append(ln)
    return "\n".join(out)


def run_perturbation(root, exe, clang):
    """对临时副本施加组合安全扰动并跑 P1。返回结果 dict。"""
    root = os.path.abspath(root)
    temp = tempfile.mkdtemp(prefix="th185_g5_perturb_")
    stats = {"files": 0, "comments": 0, "format": 0,
             "local_renames": 0, "literal_constexpr": 0, "ast_fail": 0}
    try:
        shutil.copytree(os.path.join(root, "src"), os.path.join(temp, "src"))
        shutil.copytree(os.path.join(root, "include"), os.path.join(temp, "include"))
        for base in ("src", "include"):
            for dp, _d, fns in os.walk(os.path.join(temp, base)):
                for fn in sorted(fns):
                    if not fn.endswith((".cpp", ".hpp")):
                        continue
                    path = os.path.join(dp, fn)
                    rel = os.path.relpath(path, temp).replace("\\", "/")
                    txt = open(path, encoding="utf-8").read()
                    if fn.endswith(".cpp"):
                        orig = os.path.join(root, rel.replace("/", os.sep))
                        txt, st = perturb_cpp(
                            txt, orig, root, rel, clang,
                            do_locals=(rel not in LOCAL_SKIP_FILES))
                        stats["local_renames"] += st["locals"]
                        stats["literal_constexpr"] += st["lits"]
                        stats["ast_fail"] += 1 if not st["ast_ok"] else 0
                        txt = perturb_format(txt)
                        stats["format"] += 1
                    txt = "// G5 perturbation: comments and formatting only\n" + txt
                    stats["files"] += 1
                    stats["comments"] += 1
                    open(path, "w", encoding="utf-8").write(txt)
        cmd = [sys.executable, os.path.join(root, "tools", "check_bytes.py"),
               "--root", temp, "--exe", exe]
        try:
            p = subprocess.run(cmd, capture_output=True, text=True,
                               encoding="utf-8", errors="replace", timeout=900)
        except (subprocess.TimeoutExpired, OSError) as exc:
            return {"status": "FAIL", "detail": "check_bytes failed: %s" % exc,
                    "stats": stats}
        tail = "\n".join(p.stdout.splitlines()[-12:])
        m = re.search(r"结果:\s*(\d+)\s*/\s*(\d+)\s*字节相等", p.stdout)
        matched, total = (int(m.group(1)), int(m.group(2))) if m else (0, 0)
        ok = (p.returncode == 0 and "[PASS] P1" in p.stdout and total > 0)
        return {
            "status": "PASS" if ok else "FAIL",
            "matched": matched, "total": total,
            "stats": stats,
            "check_bytes_tail": tail,
        }
    finally:
        shutil.rmtree(temp, ignore_errors=True)
