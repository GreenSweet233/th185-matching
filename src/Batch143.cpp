#include "Batch143.hpp"

namespace {
struct FloatFlag143 {
    int lo;
    unsigned char flag;
};
}  // namespace

// ===========================================================================
// 0x00494714（55 字节，/O1 /hotpatch /arch:IA32）
// 释放 ptr 指向对象的 +8/+0xc 两个回调资源与对象本身，最后清零 ptr。
// ===========================================================================
//@witness func=0x00494714 kind=thiscall
void Holder143::clear() {
    Item143* p = ptr;
    if (p) {
        if (p->f8) {
            g_cb_4af08c_143(p->f8);
        }
        if (p->fc) {
            g_cb_4af128_143(p->fc);
        }
        free_49f051_143(p);
    }
    ptr = 0;
}

// ===========================================================================
// 0x004A468D（56 字节，/O1 /hotpatch /arch:IA32）
// 指针数组释放：count&0x3fffffff 且 arr+count 不回绕时逐个 free。
// ===========================================================================
//@witness func=0x004A468D kind=cdecl
void __cdecl free_ptr_array_143(int** arr, unsigned count) {
    int i = 0;
    int n = (int)(count & 0x3fffffff);
    int** end = arr + count;
    if (end < arr) {
        n = 0;
    }
    for (; i != n; ++i) {
        free_49f051_143(*arr);
        ++arr;
    }
}

// ===========================================================================
// 0x004997B5（53 字节，/O1 /hotpatch /arch:IA32）
// 按 flag 取符号位指针，写 ±0.0 的 64 位表示（低 0、高 b<<31）。
// ===========================================================================
//@witness func=0x004997B5 kind=cdecl
extern "C" void __cdecl set_signed_zero_143(volatile unsigned char b, FloatFlag143* s) {
    if (s->flag) {
        int* p = get_499242_143(s);
        unsigned __int64 bits = (unsigned __int64)(unsigned char)b << 63;
        *(unsigned __int64*)p = bits;
    } else {
        int* p = get_499267_143(s);
        *(unsigned int*)p = (unsigned char)b << 31;
    }
}

// ===========================================================================
// 0x0049928C（64 字节，/O1 /hotpatch /arch:IA32）
// 同型，写带符号无穷大的 64/32 位表示。
// ===========================================================================
//@witness func=0x0049928C kind=cdecl
extern "C" void __cdecl set_signed_inf_143(volatile unsigned char b, FloatFlag143* s) {
    if (s->flag) {
        int* p = get_499242_143(s);
        unsigned __int64 bits = ((unsigned __int64)(unsigned char)b << 63) | 0x7ff0000000000000ULL;
        *(unsigned __int64*)p = bits;
    } else {
        int* p = get_499267_143(s);
        *(unsigned int*)p = ((unsigned char)b << 31) | 0x7f800000u;
    }
}
