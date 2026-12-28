#pragma once

// Batch153：1 个新匹配函数（x87 atan2 名称字符串尾跳 thunk，/O2）。

// 0x004BD0C0 的 .rdata 名称字符串 "atan2"（被 0x004AC5D0 的双精度 atan2 例程使用）。
extern const char g_atan2_name_153[];

// v142 /O2 下 `mov edx, <name>; jmp <impl>`：第 2 个 fastcall 参数走 edx。
extern "C" void __fastcall atan2_entry_153(int value, const char* name);
