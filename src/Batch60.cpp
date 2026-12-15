#include "Batch60.hpp"

// ===========================================================================
// 1. lazy-init 二选一 helper + 零值判断（0x0048F92E，45 字节，/O1 /arch:IA32）
// ===========================================================================
//
// 558bec 833d8c6f4d00ff ff7508 7507 e8... eb0b   if (g == -1) r=helper1(value) else ...
// 688c6f4d00 e8... 59                          (else) helper2(&g, value)
// f7d8 59 1bc0 f7d0 234508                      return r ? 0 : value  -> neg;sbb;not;and
// 5dc3                                         epilogue
//
//@witness func=0x0048F92E kind=cdecl
int __cdecl LazyChooseProbe60(int value) {
    if (g_4d6f8c == -1) return helper1_49e998(value) ? 0 : value;
    return helper2_49ea04(&g_4d6f8c, value) ? 0 : value;
}
