#include "Batch29.hpp"

// ===========================================================================
// 1. 按全局 id 选全局对象（无参数版本）
// ===========================================================================
//
// 原版字节（66 字节）：
//
// ```asm
// 8b0d 049c5700           mov  ecx, [0x579C04]     ; id（全局变量）
// 83f91d                  cmp  ecx, 0x1D
// 750c                    jne  next1
// a1 d87a4d00             mov  eax, [0x4D7AD8]
// 8b80 64340000           mov  eax, [eax+0x3464]
// c3                      ret
// next1:
// 85c9                    test ecx, ecx
// 750c                    jne  next2
// a1 e07a4d00             mov  eax, [0x4D7AE0]
// 8b80 70557c00           mov  eax, [eax+0x7C5570]
// c3                      ret
// next2:
// 83f901                  cmp  ecx, 1
// 7509                    jne  dflt
// a1 ec7a4d00             mov  eax, [0x4D7AEC]
// 8b400c                  mov  eax, [eax+0xC]
// c3                      ret
// dflt:
// a1 f47a4d00             mov  eax, [0x4D7AF4]
// 8b8488 bc4e0000         mov  eax, [eax+ecx*4+0x4EBC]
// c3                      ret
// ```
//
// 与 `0x00440330`（Batch28）同构，区别：
//   - id 来自全局 `[0x579C04]`，不是栈参数
//   - **无参数**（`ret` 无操作数 → cdecl 自由函数）
//
//@witness func=0x004407A0 kind=free
void* select_global() {
    const int id = g_579C04;
    if (id == 0x1d) {
        return *reinterpret_cast<void**>(g_p_4D7AD8 + 0x3464);
    }
    if (id == 0) {
        return *reinterpret_cast<void**>(g_p_4D7AE0 + 0x7c5570);
    }
    if (id == 1) {
        return *reinterpret_cast<void**>(g_p_4D7AEC + 0xc);
    }
    return *reinterpret_cast<void**>(g_p_4D7AF4 + id * 4 + 0x4ebc);
}

// ===========================================================================
// 2. 角度差归一化到 (-PI, PI]
// ===========================================================================
//
// 原版字节（71 字节）：
//
// ```asm
// f30f1025 1cc84b00       movss  xmm4, [0x4BC81C]     ; +PI
// 0f28d0                  movaps xmm2, xmm0           ; xmm2 = a
// 0f28da                  movaps xmm3, xmm2
// f30f5cd9                subss  xmm3, xmm1           ; d = a - b
// 0f2fdc                  comiss xmm3, xmm4
// 7610                    jbe    L1                  ; if (d <= PI)
// f30f580d 50c84b00       addss  xmm1, [0x4BC850]     ; b + 2PI
// f30f5cd1                subss  xmm2, xmm1           ; a - (b + 2PI)
// 0f28c2                  movaps xmm0, xmm2
// c3                      ret
// L1:
// 0f28c1                  movaps xmm0, xmm1           ; b
// f30f5cc2                subss  xmm0, xmm2           ; b - a
// 0f2fc4                  comiss xmm0, xmm4
// 7610                    jbe    L2                  ; if (b - a <= PI)
// f30f5c0d 50c84b00       subss  xmm1, [0x4BC850]     ; b - 2PI
// f30f5cd1                subss  xmm2, xmm1           ; a - (b - 2PI)
// 0f28c2                  movaps xmm0, xmm2
// c3                      ret
// L2:
// 0f28c3                  movaps xmm0, xmm3           ; 返回 d
// c3                      ret
// ```
//
// 语义（把 `a - b` 归一到 (-PI, PI]）：
//   - `a - b >  PI` → `a - (b + 2PI)`
//   - `b - a >  PI` → `a - (b - 2PI)`
//   - 否则返回 `a - b`
//
// ★ `__vectorcall`：两个 float 参数直接落 `xmm0`/`xmm1`，返回值在 `xmm0`。
// 写成自由函数（`self` 占 `ecx`、不用），否则成员函数会多搬参数（见 Batch23）。
//
//@witness func=0x00441350 kind=free
float __vectorcall angle_diff(void* self, float a, float b) {
    (void)self;
    if (a - b > kPi) {
        return a - (b + k2Pi);
    }
    if (b - a > kPi) {
        return a - (b - k2Pi);
    }
    return a - b;
}