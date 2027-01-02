#pragma once

// Batch189: 1 vtable slot target (.rdata vtable array, not a direct call target).
// 1 address, v142 /MT /O2 /GS- /Oy-.
//
// 语义：若 g_4d7b0c 非零且 f54 & 2，掷 roll_402800(0x4d7aa8) 得 r，
// d = r % 50 + 50 累加到 g_4d1070/g_4d1074，再经 vtable 回调 f(q, d)。
// ★ 关键 codegen：除数放局部 unsigned c = 0x32；d %= c; d += c 用就地加法；
//   回调指针声明为 __fastcall 才能生成 lea edx,[ecx-0x30] 形态。

struct VtSlot189A {
    char unknown_0[0x54];
    unsigned flags;
    int apply_roll();
};
