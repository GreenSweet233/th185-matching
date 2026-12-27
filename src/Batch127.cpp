#include "Batch127.hpp"

// ===========================================================================
// 0x0049CAAC（42 字节，/O1 /hotpatch /arch:IA32）
// 读 *p；0x77 则 p+=2，否则 check(w) 失败即返回；成功置 flag=1。
// ===========================================================================
//@witness func=0x0049CAAC kind=thiscall
void Parse127::parse() {
    unsigned short w = *p;
    if (w == 0x77) {
        p = p + 1;
    } else if (!check(w)) {
        return;
    }
    flag = 1;
}

// ===========================================================================
// 0x004A2E2D（62 字节，/O1 /hotpatch /arch:IA32）
// 稀疏 switch：0x3A4/0x3A8/0x3B5/0x3B6 各返回一个全局值，其余返回 0。
// ===========================================================================
//@witness func=0x004A2E2D kind=cdecl
int __cdecl map_code_127(int x) {
    switch (x) {
    case 0x3a4:
        return g_4b2a34_127;
    case 0x3a8:
        return g_4b2a38_127;
    case 0x3b5:
        return g_4b2a3c_127;
    case 0x3b6:
        return g_4b2a40_127;
    default:
        return 0;
    }
}

// ===========================================================================
// 0x004A10B4（49 字节，/O1 /hotpatch /arch:IA32 /guard:cf）
// 取 stdcall 回调：非空则调用 (a,b)，否则走 fallback(a)；stdcall 返回清 8 字节。
// ===========================================================================
//@witness func=0x004A10B4 kind=stdcall
int __stdcall dispatch_or_fallback_127(int a, int b) {
    typedef int (__stdcall *Fn)(int, int);
    Fn p = reinterpret_cast<Fn>(get_4a0cad_127());
    if (p) {
        return p(a, b);
    }
    return fallback_4a6c64_127(a);
}

// ===========================================================================
// 0x00493B79（42 字节，/O1 /hotpatch /arch:IA32）
// check(0) 失败返回 false；成功则 tail.invoke(f31, &f18) 并返回 true。
// ===========================================================================
//@witness func=0x00493B79 kind=thiscall
bool Runner127::go() {
    if (!check(0)) {
        return false;
    }
    tail.invoke(f31, &f18);
    return true;
}

// ===========================================================================
// 0x0049EB32（46 字节，/O1 /hotpatch /arch:IA32）
// 对 *pp 做原子自减；减到 0 时若 *pp 非哨兵则释放并写回哨兵 0x4C8DB8。
// ===========================================================================
//@witness func=0x0049EB32 kind=stdcall
void __stdcall release_if_zero_127(void** pp) {
    if (_InterlockedDecrement(reinterpret_cast<volatile long*>(*pp)) == 0) {
        if (*pp != reinterpret_cast<void*>(0x4c8db8u)) {
            freem_127(*pp);
            *pp = reinterpret_cast<void*>(0x4c8db8u);
        }
    }
}

// ===========================================================================
// 0x0049ED18（46 字节，/O1 /hotpatch /arch:IA32 /guard:cf）
// 遍历 [begin,end) 函数指针；跳过空；回调返回非 0 即返回该值，否则返回 0。
// ===========================================================================
//@witness func=0x0049ED18 kind=cdecl
int __cdecl run_until_nonzero_127(int (**begin)(), int (**end)()) {
    for (int (**p)() = begin; p != end; ++p) {
        int (__cdecl *fn)() = *p;
        if (!fn) {
            continue;
        }
        int r = fn();
        if (r) {
            return r;
        }
    }
    return 0;
}
