#include "Batch51.hpp"

// ===========================================================================
// 1. 全局缩放 -> 截断 -> 日志（0x0045AE40，59 字节）
// ===========================================================================
//
// ```asm
// f30f1005 e00f4d00        movss xmm0,[0x4d0fe0]   ; g = 1.0f
// 0f2e05 58c64b00          ucomiss xmm0,[0x4bc658] ; g 与 0.0f
// 9f f6c444 7b0d           lahf / test ah,0x44 / jnp skip
// 0f2f05 74c74b00          comiss xmm0,[0x4bc774]  ; g 与 1.0f
// 7704                     ja skip
// f30f5ec8                 divss xmm1,xmm0
// skip: f30f2cc1           cvttss2si eax,xmm1
// 68 87904b00              push 0x4b9087
// b9 a03e5700              mov ecx,0x573ea0
// 50 6a05                  push eax / push 5
// e8 ...                   call logger
// 33c0 c3                  xor eax,eax / ret
// ```
//
//@witness func=0x0045AE40 kind=cdecl
int __vectorcall FloatLogProbe51::run(float unused, float x) {
    float g = g_scale_4d0fe0;
    if (g != 0.0f && !(g > 1.0f)) x = x / g;
    int n = (int)x;
    g_log_sink_573ea0.log(5, n, g_msg_4b9087);
    return 0;
}
