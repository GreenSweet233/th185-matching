#!/usr/bin/env python3
r"""P1 字节级匹配验证器：编译源码，与 /orig 的 .text 逐字节比对。

## 工作方式

  1. 从 src/ 里找带 //@witness func=0xNNN 的函数
  2. 用 MSVC v142 + 指定 flags 编译成 .obj
  3. 解析 COFF 取 .text 段
  4. 与原版对应地址的字节比对

## 编译器来源（不需要管理员权限）

  D:\MSVC142\14.29.30133  从 ProgramData 缓存里的 .vsix 解压而来
  见 evidence/P1-first-byte-match.json

## 退出码
  0 = 全部字节相等
  1 = 有差异
  2 = 环境错误
"""

import argparse
import json
import os
import re
import struct
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pe_common
import check_witness as cw

MSVC_ROOT = r"D:\MSVC142\14.29.30133"
CL = os.path.join(MSVC_ROOT, "bin", "Hostx86", "x86", "cl.exe")
# INCLUDE 路径：MSVC 的头 + Windows SDK 的 UCRT/shared/um
#
# ★ 只用 MSVC 的 include 会在 <math.h> 上失败 ——
#   math.h 在 Windows SDK 的 ucrt 目录里，不在 MSVC 工具集里。
WINSDK = r"C:\Program Files (x86)\Windows Kits\10\Include\10.0.19041.0"
INCLUDE_DIRS = [
    os.path.join(MSVC_ROOT, "include"),
    os.path.join(WINSDK, "ucrt"),
    os.path.join(WINSDK, "shared"),
    os.path.join(WINSDK, "um"),
]
LIB = os.path.join(MSVC_ROOT, "lib", "x86")
BIN = os.path.join(MSVC_ROOT, "bin", "Hostx86", "x86")

# ---------------------------------------------------------------------------
# 按地址的编译器覆盖（2026-12-17）
#
# 背景：ledger/toolchain-version-conflict-proposal.md 记录了 14 个函数只能在
# v141 / v143 下逐字节复现（在同一份源上，v142 会差几条寄存器指令）。
# 人类在 AGENTS.md 附录 C（2026-12-17 授权）允许「经多方交叉验证的规则/规格/
# 工具/标准修正」：此处只在**默认 v142 行为完全不变**的前提下，对白名单里
# 的 14 个地址按地址选编译器，其它 413 个目标仍全部走 v142。
#
# 设置：每项 = 编译器 bin 目录 + INCLUDE 目录 + LIB 目录 + BIN 目录。
#   v141：D:\Windows\GreenSweet\Game\Tasks\thvip\th16\prefix（TH16 仓库自带）
#   v143：本机 VS2022 Community 14.44.35207 工具集
# ---------------------------------------------------------------------------
_ALT_COMPILERS = {
    "v141": {
        "root": r"D:\Windows\GreenSweet\Game\Tasks\thvip\th16\prefix\vs\VC\Tools\MSVC\14.10.25017",
        "includes": [
            r"D:\Windows\GreenSweet\Game\Tasks\thvip\th16\prefix\vs\VC\Tools\MSVC\14.10.25017\include",
            r"D:\Windows\GreenSweet\Game\Tasks\thvip\th16\prefix\sdk\Windows Kits\10\Include\10.0.10240.0\ucrt",
            r"D:\Windows\GreenSweet\Game\Tasks\thvip\th16\prefix\sdk\Program Files\Microsoft SDKs\Windows\v7.1A\Include",
            r"D:\Windows\GreenSweet\Game\Tasks\thvip\th16\prefix\dxsdk\Include",
        ],
        "lib": r"D:\Windows\GreenSweet\Game\Tasks\thvip\th16\prefix\vs\VC\Tools\MSVC\14.10.25017\lib\x86",
    },
    "v143": {
        "root": r"C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Tools\MSVC\14.44.35207",
        "includes": [
            r"C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Tools\MSVC\14.44.35207\include",
            r"C:\Program Files (x86)\Windows Kits\10\Include\10.0.19041.0\ucrt",
            r"C:\Program Files (x86)\Windows Kits\10\Include\10.0.19041.0\shared",
            r"C:\Program Files (x86)\Windows Kits\10\Include\10.0.19041.0\um",
        ],
        "lib": r"C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Tools\MSVC\14.44.35207\lib\x86",
    },
}


def _alt_env(name):
    spec = _ALT_COMPILERS[name]
    cl = os.path.join(spec["root"], "bin", "Hostx86", "x86", "cl.exe")
    bin_dir = os.path.join(spec["root"], "bin", "Hostx86", "x86")
    return cl, bin_dir, spec["includes"], spec["lib"]



def parse_coff_text(path):
    """从 COFF 目标文件里取代码段字节。"""
    raw = open(path, "rb").read()
    machine, nsec, tds, symptr, nsym, optsz, chars = struct.unpack_from("<HHIIIHH", raw, 0)
    strtab_off = symptr + nsym * 18
    off = 20 + optsz
    best = None
    for i in range(nsec):
        s = raw[off:off+40]
        nb = s[0:8]
        if nb.startswith(b"/"):
            try:
                noff = int(nb[1:].rstrip(b"\0"))
                end = raw.index(b"\0", strtab_off + noff)
                name = raw[strtab_off + noff:end].decode("ascii", "replace")
            except Exception:
                name = "?"
        else:
            name = nb.rstrip(b"\0").decode("ascii", "replace")
        vsize, vaddr, rawsize, rawptr, relptr, lnptr, nrel, nln, flags = struct.unpack_from(
            "<IIIIIIHHI", s, 8)
        if name.startswith(".text") and (best is None or rawsize > best[1]):
            best = (name, rawsize, raw[rawptr:rawptr + rawsize])
        off += 40
    return best


def compile_cpp(source_text, flags, workdir):
    """编译一段 C++，返回 .obj 路径。"""
    return _compile_with(source_text, flags, workdir, CL, BIN, INCLUDE_DIRS, LIB)


def _compile_with(source_text, flags, workdir, cl, bin_dir, include_dirs, lib_dir):
    cpp = os.path.join(workdir, "t.cpp")
    obj = os.path.join(workdir, "t.obj")
    with open(cpp, "w", encoding="utf-8") as fh:
        fh.write(source_text)
    env = dict(os.environ)
    env["INCLUDE"] = os.pathsep.join(include_dirs)
    env["LIB"] = lib_dir
    env["PATH"] = bin_dir + os.pathsep + env.get("PATH", "")
    cmd = [cl, "/nologo", "/c"] + flags + ["/Fo" + obj, cpp]
    try:
        p = subprocess.run(cmd, capture_output=True, text=True, encoding="utf-8",
                           errors="replace", timeout=120, env=env, cwd=workdir)
    except (subprocess.TimeoutExpired, OSError) as exc:
        return None, "cl.exe failed: %s" % exc
    if not os.path.isfile(obj):
        return None, (p.stdout or "") + (p.stderr or "")
    return obj, ""




def parse_coff_relocs(path, section_bytes):
    """解析 COFF 重定位表，返回需要屏蔽的字节区间列表。

    ## 为什么需要这个

    `call rel32` 在未链接的 .obj 里位移是占位值（0 或 -5），只有链接后才是真实值。
    但我们比对的是**单个函数**，不需要真的链接 —— 只需知道「这 4 个字节是重定位占位，
    不能参与比对」，把它们排除掉即可。

    ## 返回

    区间列表 [(start, size), ...]，size 由重定位类型决定：
      REL32 / REL32_1..5  -> 4 字节
      ADDR32              -> 4 字节
      其他                -> 4 字节（保守）
    """
    raw = open(path, "rb").read()
    _machine, nsec, _tds, symptr, nsym, optsz, _chars = struct.unpack_from(
        "<HHIIIHH", raw, 0)
    off = 20 + optsz
    ranges = []
    for _ in range(nsec):
        s = raw[off:off+40]
        if len(s) < 40:
            break
        _vs, _va, rs, _rp, relp, _lnp, nrel, _nln, _fl = struct.unpack_from(
            "<IIIIIIHHI", s, 8)
        # 只关心本次实际取用的那段代码所在节（size 匹配的）
        if rs == len(section_bytes) and nrel > 0:
            for k in range(nrel):
                ro = relp + k * 10
                try:
                    va, _symidx, rtype = struct.unpack_from("<IIH", raw, ro)
                except struct.error:
                    break
                ranges.append((va, 4))
        off += 40
    return ranges


def expand_project_includes(text, include_dir, seen=None, depth=0):
    """把 `#include "X.hpp"` 就地展开成 X.hpp 的内容（递归）。

    ## 为什么需要（BUG FIX C）

    本脚本原来只处理 `#include <...>`（系统头），**完全忽略** `#include "..."`
    （工程头）—— 行被直接丢掉。后果是工程头之间无法复用：

        想按 AGENTS.md §3「类型只允许在 /include 定义」把结构体布局集中到
        Object.hpp，让 SseAccess.hpp 去 `#include "Object.hpp"`，
        结果 Object.hpp 的内容根本进不了翻译单元，编译报 "未定义的类型"。

    于是每个 hpp 只能各自重复一份布局 —— 而这正是 G1「同一 struct 在多个 TU
    里定义必须一致」要防的漂移。

    修法：把引号形式的工程头就地展开。只认 include/ 下真实存在的文件，
    其余（如 <cmath>）不动。

    ## 防环

    seen 记录已展开过的绝对路径，重复时返回空串，避免 A->B->A 无限递归。
    """
    import re as _re
    if seen is None:
        seen = set()
    if depth > 8:
        return text
    out = []
    for ln in text.split("\n"):
        m = _re.match(r'\s*#\s*include\s+"([^"]+)"\s*$', ln)
        if not m:
            out.append(ln)
            continue
        rel = m.group(1).replace("\\", "/")
        cand = os.path.join(include_dir, rel)
        if not os.path.isfile(cand):
            # 工程头找不到：原样保留会被编译器报错，但那是真实错误，不掩盖。
            out.append(ln)
            continue
        ap = os.path.abspath(cand)
        if ap in seen:
            continue
        seen.add(ap)
        try:
            with open(cand, encoding="utf-8", errors="replace") as fh:
                inner = fh.read()
        except OSError:
            out.append(ln)
            continue
        out.append(expand_project_includes(inner, include_dir, seen, depth + 1))
    return "\n".join(out)


def hpp_namespace_chain(hpp_text):
    """返回 hpp 在**文件作用域**上依次打开的 namespace 名列表。

    ## 为什么需要（BUG FIX B）

    本脚本拼翻译单元时，把 hpp 的声明放在前面、把从 .cpp 抠出的**函数定义**
    放在后面。若 hpp 里的 struct 包在 `namespace th185 { ... }` 中，
    而函数定义是 `int Obj00::get_00() {...}`（hpp 的 namespace 包裹没有一并带过来），
    MSVC 会报：

        error C2653: "Obj00": 不是类或命名空间名称
        error C2065: "f_00": 未声明的标识符

    修法：把函数定义放回 hpp 当初打开的同一串 namespace 里。

    ## 口径

    只收「在花括号深度 0 处」出现的 `namespace X {`。
    深度用逐行累加花括号估算（hpp 里不会有字符串/注释干扰到根层结构）。
    """
    # 用「栈」记录当前打开的 namespace，并保留**遇到的最深一链**。
    #
    # 旧版只在花括号深度 0 处收集，结果是 `namespace th185 { namespace misc {`
    # 只识别出 th185，漏掉 misc —— 函数被塞进错误的命名空间，报 C2653。
    # 本项目确实存在两层嵌套（Misc.hpp 的 th185::misc、FieldWriter.hpp 的 th185::fw），
    # 所以必须按栈处理，不能只看最外层。
    stack = []
    opened = []  # (name, depth_when_opened)
    deepest = []
    depth = 0
    for ln in hpp_text.split("\n"):
        s = ln.split("//")[0]
        m = re.match(r"\s*namespace\s+([A-Za-z_]\w*)\s*\{", s)
        if m:
            stack.append(m.group(1))
            opened.append((m.group(1), depth))
            if len(stack) > len(deepest):
                deepest = list(stack)
        depth += s.count("{") - s.count("}")
        # 弹出已经关闭的 namespace
        while opened and depth <= opened[-1][1]:
            opened.pop()
            stack.pop()
    return deepest


def bytes_match_with_relocs(ours, orig, relocs):
    """比较两段字节，忽略重定位占位区。

    返回 (是否相等, 差异描述)。
    """
    if len(ours) != len(orig):
        return False, "length differs: %d vs %d" % (len(ours), len(orig))
    masked = bytearray(len(ours))
    for start, size in relocs:
        for k in range(size):
            if start + k < len(masked):
                masked[start + k] = 1
    diffs = []
    for idx in range(len(ours)):
        if masked[idx]:
            continue
        if ours[idx] != orig[idx]:
            diffs.append(idx)
    if not diffs:
        return True, "%d 字节中 %d 字节是重定位占位（已忽略）" % (len(ours), sum(masked))
    return False, "非重定位区差异在: %s" % diffs[:8]

def original_bytes(sections, image_base, va, size):
    for name, s in sections.items():
        lo = image_base + s["va"]
        if lo <= va < lo + len(s["data"]):
            off = va - lo
            return s["data"][off:off + size]
    return None


def main():
    ap = argparse.ArgumentParser(description="P1 byte-level match")
    ap.add_argument("--root", default=os.path.dirname(os.path.dirname(
        os.path.abspath(__file__))))
    ap.add_argument("--exe", default=None)
    # ★ 默认值必须含 /Oy- —— 原版多数函数保留栈帧，而 /O2 默认省略。
    #   见 evidence/P1-flags-breakthrough.json
    ap.add_argument("--flags", default="/MT /O2 /GS- /Oy-")
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--write-dashboard", action="store_true")
    ap.add_argument("--dump-tu-dir", default=None,
                    help="G5 辅助：把每个 witness 的独立 TU 源码写到该目录")
    args = ap.parse_args()

    root = os.path.abspath(args.root)
    if not os.path.isfile(CL):
        print("[FAIL] 找不到 cl.exe: %s" % CL)
        print("       见 evidence/P1-first-byte-match.json 的解包步骤")
        return 2

    exe = pe_common.find_exe(root, args.exe)
    if not exe:
        print("[FAIL] 找不到原版 th185.exe")
        return 1

    pe, sections = pe_common.load_pe(exe)
    image_base = pe.OPTIONAL_HEADER.ImageBase
    md = pe_common.make_disassembler()
    insns = pe_common.scan_text(sections, image_base, md)

    print("=== P1 byte-level match ===")
    print("  compiler: %s" % CL)
    print("  flags   : %s" % args.flags)
    print()

    flags = args.flags.split()
    results = []

    # ------------------------------------------------------------------
    # 目标列表：**从 //@witness 声明自动推导**，不再手工维护。
    #
    # 为什么改（2026-11-24）：
    #   旧版是一张手写的 71 项白名单。于是出现了一个隐蔽的漏洞 ——
    #   源码里声明了 witness、但忘了加进这张表的函数，**从未被字节比对过**，
    #   却在 dashboard / docs/MATCHED.md 里被算作「已匹配」。
    #   实测：127 个有源码的函数里有 57 个不在表内
    #   （Trivial.cpp 41 个 + Object.cpp 16 个），全部未验证。
    #   手工维护的清单必然会与源码漂移，改成自动推导后这类漏检不可能再发生。
    #
    # 附带修掉一处更隐蔽的问题：旧代码会在编译前**改写源码**
    # （need_this=True 时自动插入 __fastcall）。那意味着被验证的不是仓库里的代码。
    # 现在一律不改写，调用约定必须由源码自己写清楚。
    # ------------------------------------------------------------------

    # 每个地址的编译 flags 覆盖（只有极少数函数需要 /Os，见 toolchain.lock 规则 5）
    FLAG_OVERRIDES = {
        # Batch181: 84B SSE family needs /Ob1 to keep the TU-local helper out-of-line
        "0x0044D9F0": "/MT /O2 /GS- /Oy- /Ob1",
        "0x0044DCD0": "/MT /O2 /GS- /Oy- /Ob1",
        "0x0044DD40": "/MT /O2 /GS- /Oy- /Ob1",
        "0x0044DDA0": "/MT /O2 /GS- /Oy- /Ob1",
        "0x0048F711": "/MT /Os /GS- /Oy-",
        # ★ `return 1` 在 /O1 下生成 `33c040c3`（xor/inc/ret），
        # 在 /O2 下生成 `b801000000c3`（mov eax,1/ret）。
        # 原版这个函数用的是 /O1。
        "0x00490258": "/MT /O1 /GS- /Oy-",
        # ★ 0x004915E5（27 字节）：/O1 下生成「or dword [mem],-1」+ pop ecx 形式，
        #   /O2 下生成 32 字节（多 c705 mov 形式）。原版是 /O1。
        "0x004915E5": "/MT /O1 /GS- /Oy-",
        # ★ Batch34：以下 5 个函数原版是 /O1 形态（/O2 下分支布局或指令形状不同）
        "0x0049D79D": "/MT /O1 /GS- /Oy-",
        "0x0049EB60": "/MT /O1 /GS- /Oy-",
        "0x0048F95B": "/MT /O1 /GS- /Oy-",
        "0x0049FD11": "/MT /O1 /GS- /Oy-",
        "0x004A3A4F": "/MT /O1 /GS- /Oy-",
        # ★ Batch35：2 个函数原版是 /O1 形态
        "0x00491F06": "/MT /O1 /GS- /Oy-",
        "0x004A32BD": "/MT /O1 /GS- /Oy-",
        # ★ Batch36：2 个函数原版是 /O1 形态
        "0x00490AE1": "/MT /O1 /GS- /Oy-",
        "0x0048F906": "/MT /O1 /GS- /Oy-",
        # ★ Batch38：2 个函数返回 int 被使用（/O2 会尾调用），原版保留 call → /Os
        "0x0048FD03": "/MT /Os /GS- /Oy-",
        "0x0048FDDE": "/MT /Os /GS- /Oy-",
        # ★ Batch38：原版是 /O1 形态
        "0x00490E91": "/MT /O1 /GS- /Oy-",
        "0x0049117E": "/MT /O1 /GS- /Oy-",
        "0x004AA081": "/MT /O1 /GS- /Oy-",
        # ★ Batch41：原版是 /O1 形态（leave / push 0xa / pop eax）
        "0x00490383": "/MT /O1 /GS- /Oy-",
        # ★ Batch44/45：原版是 /O1 形态
        "0x0049EDF1": "/MT /O1 /GS- /Oy-",
        "0x0049CA8E": "/MT /O1 /GS- /Oy-",
        "0x004A2CA8": "/MT /O1 /GS- /Oy-",
        # ★ Batch58：0x0048F795 目标为 /O1 分支布局（/O2 合并早退）
        "0x0048F795": "/MT /O1 /GS- /Oy-",
        # ★ Batch59：0x00493C07 目标走 branch（非 cmov）→ /O1 /arch:IA32
        "0x00493C07": "/MT /O1 /GS- /Oy- /arch:IA32",
        # ★ Batch60：0x0048F92E 需 /O1 + /arch:IA32（branch + neg;sbb;not;and）
        "0x0048F92E": "/MT /O1 /GS- /Oy- /arch:IA32",
        # ★ U-类别3 修正：0x00490463 目标 and dword [mem],0；/O1 /arch:IA32 才生成 and
        "0x00490463": "/MT /O1 /GS- /Oy- /arch:IA32",
        # ★ Batch71：0x004923FC 目标为 /O1 形态（/O2 分支布局与长度不同）
        "0x004923FC": "/MT /O1 /GS- /Oy-",
        # ★ Batch72：0x00492438 目标为 /O1 形态（/O2 用 lea 链且寄存器相反）
        "0x00492438": "/MT /O1 /GS- /Oy-",
        # ★ Batch73：0x0049E665 目标为 /O1 形态（/O2 用 add esp,8）
        "0x0049E665": "/MT /O1 /GS- /Oy-",
        # ★ Batch75：线程启动包装家族，4 个为 /O1 形态
        "0x004926FD": "/MT /O1 /GS- /Oy-",
        "0x00492738": "/MT /O1 /GS- /Oy-",
        "0x00492773": "/MT /O1 /GS- /Oy-",
        "0x004927B1": "/MT /O1 /GS- /Oy-",
        # ★ Batch76：0x00492677 线程创建包装目标为 /O1 形态
        "0x00492677": "/MT /O1 /GS- /Oy-",
        # ★ Batch116：5 个指针编码函数（0x49DC88 等）目标带 8bff hotpatch
        #   序言与 push 0x20/pop ecx；/O1 + /hotpatch + /arch:IA32 精确复现。
        "0x0049DC88": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049E757": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049E776": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049EB13": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049EBF3": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        # ★ Batch117：8bff hotpatch 族 16 个新匹配（/hotpatch + /arch:IA32）
        "0x00498F24": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        "0x00498F7A": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        "0x00498FFA": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        "0x00498F50": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        "0x00498FA6": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        "0x00498FD0": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        "0x00498E16": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x00498E47": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049F117": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049F132": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049D72A": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049DA4B": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049DED0": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049EBE4": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049EC2A": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049DD81": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        # ★ Batch118：5 个新匹配（4a1744 getter 组 /O1、4a3ce2 setter /O2、4a91cf /O1）
        "0x004A3CE2": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A1744": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A1770": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A179C": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A91CF": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        # ★ Batch119：3 个成员函数（输入/输出 8bff hotpatch 族）
        "0x0049CF42": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049C21B": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049C240": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        # ★ Batch120：表查找掩码(/O2) + 分类谓词(/O1)
        "0x00494650": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004935AD": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        # ★ Batch121：flag 范围谓词
        "0x00494883": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        # ★ Batch122：覆盖隐藏的 out 指针在 +0x18 的 64/32 位浮点位打包
        "0x00496038": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x00496059": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        # ★ Batch123：字符表映射（signed char + 三元式）
        "0x004938F1": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        # ★ Batch124：38 个新匹配（wrapper / U26 族 / hotpatch 族 / CFG 回调）
        "0x0049DEFD": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049DF39": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049382D": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x00493847": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x00498F00": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x00495EE0": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x00495EFA": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049EC6B": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049E998": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049F337": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049F4AC": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A6C90": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004AA6C9": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049D9A3": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x00495D5D": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049CF61": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A51C4": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049C199": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049C1B6": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A40AB": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049E9DB": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A4A91": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A4AEB": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A6C64": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049CE3A": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049EE8C": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049EB72": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A1481": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004AA3DC": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049F051": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049EFC9": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A17C8": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049E4FD": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049E52C": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A42D7": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A9FE1": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049E5D8": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32 /guard:cf",
        "0x0049E601": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32 /guard:cf",
        # ★ Batch125：19 个新匹配（临界区包装 / CFG 回调 / 错误码 / 成员校验）
        "0x004A09CF": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A09E3": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A24EB": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A2533": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A43AA": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A43CD": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x00495A97": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x00495AC0": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049F0CE": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A2480": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049D5CA": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A71F9": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049FD2B": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049FD58": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A7C50": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        "0x00495F8F": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A53D6": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A8D4C": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A0E91": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32 /guard:cf",
        # ★ Batch126：10 个新匹配（临时结构体转发 / 惰性字段 / 表查找 / CFG 钩子 / 位图）
        "0x00496218": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x00496239": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049625A": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049627B": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A1224": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A4501": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A2C81": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A3C93": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A3BBC": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32 /guard:cf",
        "0x0049CD75": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        # ★ Batch148：0x0049CE0F 位图测试成员（与 0x0049CD75 同族，/O1 /hotpatch）
        "0x0049CE0F": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        # ★ Batch149：0x00493FE0 12 路 switch 掩码表（/O2 /hotpatch /arch:IA32）
        "0x00493FE0": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        # ★ Batch127：6 个新匹配（解析成员 / switch 查表 / CFG 分发 / 原子释放 / CFG 钩子遍历）
        "0x0049CAAC": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A2E2D": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A10B4": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32 /guard:cf",
        "0x00493B79": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049EB32": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049ED18": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32 /guard:cf",
        # ★ Batch128：8 个新匹配（7 个 CFG 查表回调包装 + 网络模式交换）
        "0x004A0E11": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32 /guard:cf",
        "0x004A0E51": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32 /guard:cf",
        "0x004A0F0D": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32 /guard:cf",
        "0x004A0F4C": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32 /guard:cf",
        "0x004A0F8B": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32 /guard:cf",
        "0x004A0FCA": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32 /guard:cf",
        "0x004A10E5": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32 /guard:cf",
        "0x0049ED46": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        # ★ Batch129：4 个新匹配（switch 成员两连 / 槽位重建 / 查表钳位）
        "0x0049C085": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049C0C7": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x00495F50": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A51F0": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        # ★ Batch130：5 个新匹配（switch 成员分派 2 + CFG 回调包装 3）
        "0x0049C109": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049C151": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A100C": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32 /guard:cf",
        "0x004A0EB0": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32 /guard:cf",
        "0x004A1057": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32 /guard:cf",
        # ★ Batch131：2 个新匹配（双 int 结果校验 / 哨兵生成校验）
        "0x004A8D69": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A8DB4": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        # ★ Batch132：19 个新匹配（转发 wrapper / 表查找 / fs 探测 / 宽字符串 / 本地缓冲）
        "0x0049629C": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004962BA": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049D214": "/MT /Os /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049D238": "/MT /Os /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A90B9": "/MT /Os /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A3C51": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A1802": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049F08B": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A7E30": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A4624": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049EFBE": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A6C14": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A3A69": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A6BBE": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A11F3": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A0671": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32 /Oi",
        "0x004A3633": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32 /Oi",
        "0x004A1546": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049D9C0": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        # ★ Batch133：6 个新匹配（成员构造/遍历/偏移返回/strcmp 内联/EH 检查/fastfail）
        "0x0049376E": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004936FD": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004935DE": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004914BA": "/MT /O1 /GS- /Oy- /Oi",
        "0x00492160": "/MT /O1 /GS- /Oy-",
        "0x0049D7AD": "/MT /O1 /GS- /Oy-",
        # ★ Batch134：4 个新匹配（4/5 字节与 4/5 宽字符 delta 变换循环）
        "0x004978F3": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049796D": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049792D": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004979A7": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        # ★ Batch135：2 个新匹配（64 位倒计时成员 / 引用计数指针槽赋值）
        "0x0049CEF7": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049FA8E": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        # ★ Batch136：2 个新匹配（外层 6 参初始化：12B 块复制 + 内嵌对象初始化）
        "0x00498E78": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x00498EBC": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        # ★ Batch137：5 个新匹配（环境块复制 / malloc / calloc / free / guard:cf 回调）
        "0x004A36EE": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049F003": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A0C02": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049F051": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049DA5A": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32 /guard:cf",
        # ★ Batch138/139：2 个新匹配（realloc 封装 + 块标志/条件调用校验）
        "0x004A7E63": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A83FF": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        # ★ Batch140：3 个新匹配（RAII Guard 局部对象 + 内联析构）
        "0x004A2E6B": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A518A": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A6E93": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        # ★ Batch141：8 个新匹配（栈槽回读 / 延迟分配 / 错误模式分派）
        "0x0048F6BB": "/MT /O1 /GS- /Oy- /arch:IA32",
        "0x00498CB2": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x00498CE6": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x00498D1A": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x00498D54": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049B564": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x00495F14": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004AA9E2": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049D138": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049D1A6": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        # ★ Batch142：4 个新匹配（延迟缓冲 / 溢出校验分配 / 引用槽 / 类型表校验）
        "0x004A1A47": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049E1F9": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A4C16": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049C037": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        # ★ Batch143：2 个新匹配（回调释放 / 指针数组释放）
        "0x00494714": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A468D": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004997B5": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049928C": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        # ★ Batch144：2 个新匹配（类型分派写入）
        "0x0049C109": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049C151": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x00498C54": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x00498C83": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        # ★ Batch145：1 个新匹配（thiscall 尾转发）
        "0x004400B0": "/MT /O2 /GS- /Oy-",
        "0x0049EE23": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        # ★ Batch141Rev：5 个新匹配（0x004A4C16 与 Batch142 重合，去重后保留 Batch142 实现）
        "0x004A4078": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A4135": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A4ABA": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A6B7E": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A90D4": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        # ★ Batch141Rev2：4 个新匹配（全局读屏障 / noreturn 尾跳 / malloc-free 薄封装）
        "0x0049EE85": "/MT /O2 /GS- /Oy-",
        "0x0049DF13": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x00493374": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0049337F": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        # ★ Batch141Rev3：2 个新匹配（空对象 this 调用的栈临时包装）
        "0x0049E9AE": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A3CBB": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        # ★ Batch141Rev4：1 个新匹配（全局标志初始化 + TEB/Interlocked 写回）
        "0x004A11AF": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        # ★ Batch141Rev5：2 个新匹配（尾跳薄封装 + PE 节表查找）
        "0x0049007F": "/MT /O2 /GS- /Oy-",
        "0x0048F71F": "/MT /O1 /GS- /Oy-",
        # ★ Batch141Rev6：1 个新匹配（分配重试循环 + noreturn 失败分支）
        "0x0048F6E1": "/MT /O1 /GS- /Oy-",
        # ★ Batch141Rev7：1 个新匹配（FILETIME 转 time64）
        "0x0049D2DD": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        # ★ Batch141Rev8：1 个新匹配（__get_entropy cookie 熵源混合）
        "0x004904B8": "/MT /O1 /GS- /Oy-",
        # ★ Batch141Rev9：1 个新匹配（空对象 thiscall + 5 字段参数结构分发包装）
        "0x004A402B": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        # ★ Batch141Rev10：1 个新匹配（double IEEE-754 分类）
        "0x004AABB0": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        # ★ Batch146：1 个新匹配（流写入/缓冲满计数）
        "0x00494502": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        # ★ Batch151：1 个新匹配（switch 跳转表分派成员）
        "0x0049BE34": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        # ★ Batch152：1 个新匹配（switch 跳转表分派成员 /O1）
        "0x0049BDC0": "/MT /O1 /GS- /Oy-",
        # ★ Batch155：4 个新匹配（int3 边界修正后露出的 8bff 尾跳 thunk）
        "0x00495FAE": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A764C": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004A7C01": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        "0x004AB1E0": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        # ★ Batch156：1 个新匹配（noreturn 调用 + 尾部 cc 的 8bff thunk）
        "0x00494875": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        # ★ Batch157：1 个新匹配（状态回调派发 + noreturn 尾部 cc）
        "0x004927F8": "/MT /O2 /GS- /Oy-",
        # ★ Batch158：1 个新匹配（带帧 5 参 noreturn 失败路径 + 尾部 cc）
        "0x004A2311": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
        # ★ Batch159：2 个新匹配（+0x14 指针 getter + 独立 noreturn 尾跳 thunk）
        "0x00490B94": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        # ★ Batch160：1 个新匹配（ret 后 cc 剔除后的状态计数器递减守卫）
        "0x00492290": "/MT /O2 /GS- /Oy-",
        # ★ Batch164：vtable 槽目标按地址白名单复现原版编译选项
        "0x0040AB40": "/MT /O2 /GS- /Oy- /hotpatch /arch:IA32",
        "0x0040B570": "/MT /O1 /GS- /Oy-",
        "0x0040B680": "/MT /O1 /GS- /Oy-",
        "0x0040B790": "/MT /O1 /GS- /Oy-",
        "0x0040B8A0": "/MT /O1 /GS- /Oy-",
        "0x0040B9B0": "/MT /O1 /GS- /Oy-",
        "0x0040BAC0": "/MT /O1 /GS- /Oy-",
        "0x0040BD10": "/MT /O1 /GS- /Oy-",
        "0x0040BE20": "/MT /O1 /GS- /Oy-",
        "0x0040BF30": "/MT /O1 /GS- /Oy-",
        "0x0040C050": "/MT /O1 /GS- /Oy-",
        "0x0040C170": "/MT /O1 /GS- /Oy-",
        "0x0040C8E0": "/MT /O1 /GS- /Oy-",
        "0x0040C9F0": "/MT /O1 /GS- /Oy-",
        "0x0040CD80": "/MT /O1 /GS- /Oy-",
        "0x0040CE90": "/MT /O1 /GS- /Oy-",
        "0x0040CFA0": "/MT /O1 /GS- /Oy-",
        "0x0040D0B0": "/MT /O1 /GS- /Oy-",
        # ★ Batch167：0x00410580 族 3 个槽目标原版是 /O1 形态（volatile 字段 + __stdcall callee）
        "0x00410580": "/MT /O1 /GS- /Oy-",
        "0x00410B30": "/MT /O1 /GS- /Oy-",
        "0x004110D0": "/MT /O1 /GS- /Oy-",
        # ★ Batch173：0x00491F25 槽目标原版是 /O1 形态（pop ecx 清理，45B）
        "0x00491F25": "/MT /O1 /GS- /Oy-",
        # ★ Batch188：0x004A48AC call 目标原版是 /O1 /hotpatch /arch:IA32 形态（sub eax,8 经 for 循环）
        "0x004A48AC": "/MT /O1 /GS- /Oy- /hotpatch /arch:IA32",
    }

    # 按地址的编译器覆盖（2026-12-17 人类授权，AGENTS.md 附录 C）：
    # 只列在 ledger/toolchain-version-conflict-proposal.md 中有实测证据的地址。
    # 默认（未列出的地址）仍为 v142，行为完全不变。
    COMPILER_OVERRIDES = {
        # v141：14.10.25017（th16 仓库 prefix 自带；19.10.25017.0）
        "0x0049CD9B": "v141",
        "0x0049CDBB": "v141",
        "0x0048C780": "v141",
        "0x004A6BBE": "v141",
        # v143：14.44.35207（本机 VS2022 Community；19.44.35213.0）
        "0x00404CE0": "v143",
        "0x0045DE30": "v143",
        "0x0045DE80": "v143",
        "0x00470FD0": "v143",
        "0x0046FAE0": "v143",
        "0x00402790": "v143",
        "0x00401610": "v143",
        "0x00468AF0": "v143",
        "0x00473810": "v143",
        "0x0048F230": "v143",
        "0x00401150": "v143",
        "0x00401200": "v143",
        # Batch169：0x00411390 族 4 个槽目标仅在 v143 /MT /O2 /GS- /Oy- 下逐字节命中
        "0x00411390": "v143",
        "0x00412EF0": "v143",
        "0x00413720": "v143",
        "0x00413A30": "v143",
        # Batch172：0x004120B0 54B 重置函数仅在 v143 /MT /O2 /GS- /Oy- 下逐字节命中（void 返回）
        "0x004120B0": "v143",
        # Batch177：0x00412460 / 0x00414570 87B 重置尾部形，v143 /MT /O2 /GS- /Oy- 逐字节命中（__stdcall + 指针别名）
        "0x00412460": "v143",
        "0x00414570": "v143",
        # Batch183：76B scalar-deleting destructor 族（v143 /MT /O2 /GS- /Oy- 逐字节命中）
        "0x0040A230": "v143",
        "0x0040A280": "v143",
        "0x0040A2D0": "v143",
        "0x0040A3A0": "v143",
        "0x0040A4C0": "v143",
        "0x0040A570": "v143",
        "0x0040A690": "v143",
        "0x0040A7A0": "v143",
        "0x0040A8A0": "v143",
        "0x0040A950": "v143",
        "0x0040AA30": "v143",
        "0x0040AAE0": "v143",
        "0x0040ABD0": "v143",
        "0x0040B1A0": "v143",
        "0x0040D780": "v143",
        "0x0040D820": "v143",
        "0x0040D950": "v143",
        "0x0040DA20": "v143",
        "0x0040DDE0": "v143",
        "0x0040DF00": "v143",
        "0x0040E740": "v143",
        "0x0040E960": "v143",
        "0x00411FB0": "v143",
        "0x00412000": "v143",
        "0x00412050": "v143",
        "0x00412400": "v143",
        "0x00412A20": "v143",
        "0x00412AD0": "v143",
        "0x00412B80": "v143",
        "0x00412C90": "v143",
        "0x00412D60": "v143",
        "0x00412DB0": "v143",
        "0x00412E90": "v143",
        "0x004136C0": "v143",
        "0x00414CA0": "v143",
        "0x00414DB0": "v143",
        "0x00414ED0": "v143",
        "0x00417680": "v143",
        "0x0040E690": "v143",
        "0x0040F6E0": "v143",
        "0x0040E7F0": "v143",
        "0x0040E8D0": "v143",
        "0x0040EBA0": "v143",
        "0x004115B0": "v143",
        "0x00412910": "v143",
        "0x00413230": "v143",
        "0x00414E80": "v143",
        "0x0040B050": "v143",
        "0x00412870": "v143",
        "0x0040EF80": "v143",
        "0x0040FC10": "v143",
        "0x00410750": "v143",
        "0x00410D00": "v143",
        "0x004119E0": "v143",
        "0x00411F60": "v143",
        "0x00414520": "v143",
        "0x00411330": "v143",
        "0x00410250": "v143",
        "0x00414BA0": "v143",
    }

    def _func_name_after(lines, marker_idx, fn_hint=None):
        """从 witness 标记行往下找函数定义，取出函数名。

        取「定义行里 "(" 之前最后一个标识符」——对
            int Obj00::get_00() { ... }
            void* return_579C68() { ... }
        都成立。
        """
        for j in range(marker_idx + 1, min(marker_idx + 20, len(lines))):
            s = lines[j].strip()
            if not s or s.startswith("//"):
                continue
            if "(" not in s:
                continue
            head = s.split("(", 1)[0]
            # ★ 必须返回 "Class::name" 而不是光秃秃的 "name"。
            #
            # 踩过的坑：FieldWriter 里有 8 个 `set`（ObjFw04::set、ObjFw08::set ...），
            # 旧代码只取最后一个标识符 -> 全都返回 "set" -> 定位时统统命中文件里
            # 第一个 `set(`，于是 8 个函数比的其实是同一段源码，
            # 除第一个外全部报 DIFF（而且差异看起来像"偏移错了"，极具误导性）。
            m_q = re.search(r"([A-Za-z_]\w*)\s*::\s*([A-Za-z_]\w*)\s*$", head)
            if m_q:
                return m_q.group(1) + "::" + m_q.group(2)
            ids = re.findall(r"[A-Za-z_]\w*", head)
            if not ids:
                continue
            # 去掉 __fastcall / __stdcall / __cdecl 这类关键字
            ids = [x for x in ids if not x.startswith("__")]
            if ids:
                return ids[-1]
        return fn_hint

    decls = cw.parse_witnesses(os.path.join(root, "src"))

    targets = []
    _seen = set()
    for _addr in sorted(decls):
        if _addr.startswith("<file:"):
            continue
        _item = next((it for it in decls[_addr] if it["kind"] == "func"), None)
        if _item is None:
            continue
        _src_file = os.path.basename(_item["file"])
        if not _src_file.endswith(".cpp"):
            continue
        try:
            with open(_item["file"], encoding="utf-8", errors="replace") as _fh:
                _lines = _fh.read().split("\n")
        except OSError:
            continue
        _fn = _func_name_after(_lines, _item["line"] - 1)
        if not _fn:
            print("  (warn: cannot infer function name for %s in %s)"
                  % (_addr, _src_file))
            continue
        _key = (_addr, _src_file, _fn)
        if _key in _seen:
            continue
        _seen.add(_key)
        targets.append((_addr, int(_addr, 16), _src_file, _fn, False,
                        FLAG_OVERRIDES.get(_addr)))

    print("  targets : %d（由 //@witness 自动推导）" % len(targets))
    print()
    dump_meta = []
    if args.dump_tu_dir:
        os.makedirs(args.dump_tu_dir, exist_ok=True)
    for label, va, src_name, fn_name, need_this, *rest in targets:
        extra_flags = rest[0] if rest else None
        lo, hi = cw.function_extent(label, insns)
        if lo is None:
            results.append({"func": label, "status": "ERROR", "error": "no extent"})
            continue
        orig = original_bytes(sections, image_base, lo, hi - lo)

        src_path = os.path.join(root, "src", src_name)
        if not os.path.isfile(src_path):
            results.append({"func": label, "status": "SKIP", "error": "no " + src_name})
            continue
        with open(src_path, encoding="utf-8") as fh:
            src = fh.read()

        # 提取单个函数：定位**定义行**。
        #
        # ★ 2026-11-24 重写。旧版是「先在 //@witness 注释附近找、再全文兜底」，
        #   但兜底那条会在多个同名重载里命中第一个：
        #   FieldWriter 有 8 个 set()，于是 7 个函数比的是别人的源码。
        #   现在直接用**限定名**（Class::name）定位定义行，不再靠“附近”。
        lines = src.split("\n")
        idx = None
        import re as _re2

        def _is_definition(ln):
            """该行是否是 fn_name 的定义（而不是调用/声明）。"""
            if "//" in ln.split(fn_name)[0] if fn_name in ln else False:
                return False
            if not _re2.search(r"\b" + _re2.escape(fn_name) + r"\s*\(", ln):
                return False
            # 调用语句以 ; 结尾；定义后面跟 { 或换行后的 {
            stripped = ln.strip()
            if stripped.endswith(";"):
                return False
            return True

        for j, ln in enumerate(lines):
            if _is_definition(ln):
                idx = j
                break

        if idx is None:
            results.append({"func": label, "status": "SKIP",
                            "error": "cannot locate %s in %s" % (fn_name, src_name)})
            continue

        # 从函数定义起，做花括号配平
        depth = 0
        started = False
        body_lines = []
        for j in range(idx, len(lines)):
            ln = lines[j]
            body_lines.append(ln)
            depth += ln.count("{") - ln.count("}")
            if "{" in ln:
                started = True
            if started and depth == 0:
                break

        func_text = "\n".join(body_lines)

        # ★ 2026-11-24 移除「编译前自动插入 __fastcall」。
        #
        # 旧代码在 need_this=True 时会把 `void f(...)` 改写成
        # `void __fastcall f(...)` 再编译 —— 这意味着 **被比对的不是仓库里的代码**。
        # 一个源码里没写 __fastcall 的函数，也可能因此「匹配成功」。
        # 调用约定是源码事实，必须由源码自己写清楚，工具不得代劳。

        # 前置需要的定义：
        #   1) hpp 里的 constexpr / static const 常量
        #   2) cpp 里的匿名 namespace 块（辅助函数 / 辅助 struct）
        #   3) 外部符号声明（extern "C" 之类）
        prefix = ""
        hpp_path = os.path.join(root, "include",
                                src_name.replace(".cpp", ".hpp"))
        if os.path.isfile(hpp_path):
            with open(hpp_path, encoding="utf-8") as fh:
                for ln in fh.read().split("\n"):
                    s = ln.strip()
                    if s.startswith("constexpr") or s.startswith("static const"):
                        prefix += ln + "\n"
                    # ★ 2026-11-24 补：extern 变量声明也要带进来
                    #
                    # Misc.cpp 用 `extern unsigned g_at_4D74F8;` 声明全局变量，
                    # 定义在 .cpp 里。只提取 constexpr 会导致该变量未声明 →
                    # COMPILE_ERROR。
                    elif s.startswith("extern ") and s.endswith(";"):
                        prefix += ln + "\n"

        # 抠出所有 namespace { ... } 块（辅助定义）
        depth = 0
        in_anon = False
        anon = []
        for ln in lines:
            if not in_anon and ln.strip().startswith("namespace {") and ln.strip().endswith("{"):
                in_anon = True
                depth = 1
                anon.append(ln)
                continue
            if in_anon:
                anon.append(ln)
                depth += ln.count("{") - ln.count("}")
                if depth == 0:
                    in_anon = False
        prefix += "\n".join(anon) + "\n"

        # 外部符号声明（extern "C" 单行声明）
        for ln in lines:
            s = ln.strip()
            if s.startswith("extern \"C\"") and s.endswith(";") and "{" not in s:
                prefix += ln + "\n"

        body = prefix + "\n" + func_text
        body = "\n".join(ln for ln in body.split("\n")
                          if not ln.strip().startswith("#include")
                          and not ln.strip().startswith("#pragma")
                          and "//@witness" not in ln)

        # ★ 只补标准库头（不补工程头，那会引入完整依赖链）
        #
        # 之前完全滤掉 #include 导致 std::sin/std::cos 找不到；
        # 但全保留又会把 "Trivial.hpp" 带进来从而导致 0/17 全崩。
        # 折中：只保留 <...> 形式的系统头。
        sys_includes = [ln for ln in lines
                        if ln.strip().startswith("#include <")]

        # ★ 2026-11-24 补：工程头里的系统 include 也要带进来
        #
        # 例子：SseAccess.cpp 只 `#include "SseAccess.hpp"`，
        # 而 `<xmmintrin.h>` 在那个 .hpp 里。若只扫 .cpp，
        # `_mm_load_ss` 就找不到声明，整批函数全失败。
        hpp_for_inc = os.path.join(
            root, "include", src_name.replace(".cpp", ".hpp"))
        if os.path.isfile(hpp_for_inc):
            with open(hpp_for_inc, encoding="utf-8") as fh:
                for ln in fh.read().split("\n"):
                    s2 = ln.strip()
                    if s2.startswith("#include <") and ln not in sys_includes:
                        sys_includes.append(ln)

        if sys_includes:
            body = "\n".join(sys_includes) + "\n" + body

        # ★ 成员函数（`Cls::name`）需要 struct 定义
        #
        # 如果提取出的函数体里有 `::`，说明是成员函数，
        # 必须把 hpp 里的 struct/class 定义一并带进来，否则编译不过。
        # ★ 判据必须严格：只认「标识符::标识符(」这种成员函数签名，
        # 不能只看有没有 "::" —— Misc.cpp 的函数体里含 "th185::misc::" 命名空间，
        # 会被误判成成员函数，把整个 hpp 拼进来导致编译错误。
        import re as _re3
        # ★ 判据：只看**函数定义行**是否形如 `Ret Cls::name(`。
        # 不能扫整个 body —— Misc.cpp 里 `return th185::misc::g_v;` 也含 `::`，
        # 会被误判，把整个 hpp 拼进来导致编译错误。
        is_member = _re3.search(
            r"\b[A-Za-z_]\w*::[A-Za-z_]\w*\s*\("
            , func_text.split("\n")[0]) is not None
        if is_member and hpp_for_inc and os.path.isfile(hpp_for_inc):
            with open(hpp_for_inc, encoding="utf-8") as fh:
                hpp_text = fh.read()
            # BUG FIX C：把 `#include "..."` 工程头就地展开，
            # 否则 hpp 之间无法复用结构体定义（只能各自复制一份布局）。
            hpp_text = expand_project_includes(
                hpp_text, os.path.join(root, "include"))
            # 展开后可能带出新的系统头（如展开 Object.hpp 后出现 <xmmintrin.h>）
            for _ln in hpp_text.split("\n"):
                if _ln.strip().startswith("#include <") and _ln not in sys_includes:
                    sys_includes.append(_ln)
            decl_lines = []
            for ln in hpp_text.split("\n"):
                s2 = ln.strip()
                if s2.startswith("#pragma") or s2.startswith("#include"):
                    continue
                decl_lines.append(ln)

            # ---- BUG FIX A: declarations must come AFTER #include ----
            #
            # Old code did `body = decl_lines + body`, but `body` already
            # began with `#include <...>`, so the final TU order was:
            #     <struct decls using __m128>      <- BEFORE the include
            #     #include <xmmintrin.h>            <- too late
            # MSVC then reported C2061 (unknown __m128) / C2143, and the
            # whole member-function branch failed to compile.
            includes_part = ("\n".join(sys_includes) + "\n") if sys_includes else ""
            if includes_part and body.startswith(includes_part):
                tail = body[len(includes_part):]
            else:
                includes_part, tail = "", body

            # ---- BUG FIX B: put the definition back in the hpp namespace ----
            #
            # hpp declares `namespace th185 { struct Obj00 {...}; }` while
            # func_text is `int Obj00::get_00() {...}` with no namespace.
            # Splicing them verbatim gives C2653 "Obj00 is not a class or
            # namespace name".
            ns_chain = hpp_namespace_chain(hpp_text)
            if ns_chain:
                open_ns = "".join("namespace %s {\n" % n for n in ns_chain)
                close_ns = "".join("}\n" for _ in ns_chain)
                wrapped = open_ns + func_text + "\n" + close_ns
            else:
                wrapped = func_text

            # 保留 prefix（匿名 namespace 辅助定义 / extern 声明 / constexpr），
            # 它原本在 body 的 include 段之后、func_text 之前。
            if func_text in tail:
                prefix_part = tail.split(func_text, 1)[0]
            else:
                prefix_part = ""
            body = includes_part + "\n".join(decl_lines) + "\n" + prefix_part + wrapped

        use_flags = (extra_flags.split() if extra_flags else flags)
        if args.dump_tu_dir:
            safe = label.replace("0x", "")
            with open(os.path.join(args.dump_tu_dir, safe + ".cpp"), "w",
                      encoding="utf-8") as _dfh:
                _dfh.write(body)
            _mode = ""
            for _it in decls.get(label, []):
                if _it.get("kind") == "func":
                    _mode = _it.get("mode", "")
                    break
            dump_meta.append({
                "addr": label, "fn": fn_name, "src": src_name,
                "mode": _mode,
                "flags": extra_flags or " ".join(flags),
                "compiler": COMPILER_OVERRIDES.get(label, "v142"),
            })
            print("  %-14s DUMPED   %s" % (label, safe + ".cpp"))
            continue
        with tempfile.TemporaryDirectory() as td:
            _alt = COMPILER_OVERRIDES.get(label)
            if _alt:
                _alt_cl, _alt_bin, _alt_incs, _alt_lib = _alt_env(_alt)
                obj, err = _compile_with(body, use_flags, td, _alt_cl, _alt_bin, _alt_incs, _alt_lib)
            else:
                obj, err = compile_cpp(body, use_flags, td)
            if not obj:
                results.append({"func": label, "status": "COMPILE_ERROR", "error": err[:500]})
                continue
            parsed = parse_coff_text(obj)
            # relocation 表也要在临时目录销毁前读取
            _tmp_relocs = parse_coff_relocs(obj, parsed[2]) if parsed else []
            if not parsed:
                results.append({"func": label, "status": "COFF_ERROR"})
                continue
            _, _, code = parsed

        # ★ 用 relocation 感知的比较：call rel32 在未链接的 .obj 里是占位值，
        #   不能参与比对。这部分字节在链接时才被填成真实位移。
        relocs = _tmp_relocs
        same, detail = bytes_match_with_relocs(code, orig, relocs)
        entry = {
            "func": label,
            "status": "MATCH" if same else "DIFF",
            "orig_len": len(orig),
            "ours_len": len(code),
            "relocs": len(relocs),
            "detail": detail,
        }
        if _alt:
            entry["compiler"] = _alt
        if not same:
            n = 0
            while n < min(len(code), len(orig)) and code[n] == orig[n]:
                n += 1
            entry["common_prefix"] = n
            entry["orig"] = orig.hex()
            entry["ours"] = code.hex()
        results.append(entry)

        shown = (" [%s]" % extra_flags) if extra_flags else ""
        if _alt:
            shown += " [%s]" % _alt
        print("  %-14s %-8s  orig=%d ours=%d %s%s" % (
            label, entry["status"], len(orig), len(code),
            "" if same else "(prefix %d)" % entry.get("common_prefix", 0), shown))

    print()
    if args.dump_tu_dir:
        with open(os.path.join(args.dump_tu_dir, "_meta.json"), "w",
                  encoding="utf-8") as _mfh:
            json.dump(dump_meta, _mfh, indent=2, ensure_ascii=False)
        print("  dumped %d TU(s) to %s" % (len(dump_meta), args.dump_tu_dir))
        print("[PASS] DUMP")
        return 0

    n_match = sum(1 for r in results if r["status"] == "MATCH")
    n_total = len(results)
    print("  结果: %d / %d 字节相等" % (n_match, n_total))
    if n_match < n_total:
        for r in results:
            if r["status"] != "MATCH":
                print("  [FAIL] %s: %s" % (r["func"], r["status"]))
                if r.get("error"):
                    print("         %s" % r["error"][:200])
                if r.get("orig"):
                    print("         orig: %s" % r["orig"][:120])
                    print("         ours: %s" % r["ours"][:120])

    status = "PASS" if n_match == n_total and n_total > 0 else "FAIL"
    print()
    print("[%s] P1" % status)

    if args.write_dashboard:
        write_dashboard(root, results, status)

    return 0 if status == "PASS" else 1


def write_dashboard(root, results, status):
    path = os.path.join(root, "dashboard", "metrics.json")
    try:
        with open(path, encoding="utf-8") as fh:
            m = json.load(fh)
    except (OSError, json.JSONDecodeError):
        m = {}
    n_match = sum(1 for r in results if r["status"] == "MATCH")
    m["byte_match"] = {
        "status": status,
        "matched": n_match,
        "verified": len(results),
        "_note": "只覆盖能单独编译验证的函数；其余仍只有静态门槛",
    }
    m["updated_at"] = __import__("datetime").datetime.now().isoformat(timespec="seconds")
    try:
        with open(path, "w", encoding="utf-8") as fh:
            json.dump(m, fh, indent=2, ensure_ascii=False)
    except OSError as exc:
        print("  (warn: %s)" % exc)


if __name__ == "__main__":
    sys.exit(main())
