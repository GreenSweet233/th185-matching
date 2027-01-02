#pragma once

// Batch187: vtable slot target (.rdata vtable array, not a direct call target).
// 1 address, v142 /MT /O2 /GS- /Oy-.
//
// 语义：把 f58 减 0x32 后夹在 [0x64, g_4d107c] 区间内，再把结果写回 g_4d1078。
// ★ 关键 codegen：减法必须写成 unsigned 回绕（u -= 0x32u; v = (int)u;），
//   否则 MSVC 会把 add eax,-imm 规范化为 sub eax,imm（83e832 vs 目标 83c0ce）。

struct VtSlot187A {
    char unknown_0[0x58];
    volatile int f58;
    int step_down();
};
