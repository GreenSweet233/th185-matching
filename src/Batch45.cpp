#include "Batch45.hpp"
#include <xmmintrin.h>

extern "C" long __cdecl _InterlockedExchange(long volatile*, long);

// ===========================================================================
// 1. SIMD 掩码（0x00404920，8 字节）
// ===========================================================================
//
// ```asm
// 0f5405 60cb4b00         andps xmm0, dword [0x4BCB60]  ; 16 字节掩码
// c3                      ret
// ```
//
//@witness func=0x00404920 kind=free
__m128 __vectorcall mask_sign(__m128 v) {
    return _mm_and_ps(v, g_mask4BCB60);
}

// ===========================================================================
// 2. 原子交换 1 并返回旧值（0x0049EDF1，11 字节，/O1）
// ===========================================================================
//
// ```asm
// 33c0                    xor eax,eax
// b9 04754d00             mov ecx,0x4D7504
// 40                      inc eax
// 8701                    xchg dword [ecx],eax
// c3                      ret
// ```
//
//@witness func=0x0049EDF1 kind=free
int exchange_low_dword() {
    return _InterlockedExchange(&g_4D7504, 1);
}
