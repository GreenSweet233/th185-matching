// Batch162：0x0047FD20（39 字节，v142 /MT /O2 /GS- /Oy-）双输出极坐标缩放。
// 形状与 ZUN_ASM_SINCOSMUL_PTRS 一致（th16/src/ZunAsm.h）。

#pragma once

#include "ZunAsm185.hpp"

struct PolarDst2 {
    float out_x;

    void __fastcall scale(float* out_y, float angle, float radius);
};
