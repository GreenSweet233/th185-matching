#pragma once

// Batch134：4 个新匹配函数（4/5 字节与 4/5 宽字符表的 delta 变换循环）。

// ---- 外部表 ----
extern unsigned char g_4b14a8[4];
extern unsigned char g_4b14ac[4];
extern unsigned char g_4b1498[5];
extern unsigned char g_4b14a0[5];
extern unsigned short g_4b1488[4];
extern unsigned short g_4b1490[4];
extern unsigned short g_4b1470[5];
extern unsigned short g_4b147c[5];

// ---- 外部 helper（thiscall 语义，1 参经 ecx 传递的 fastcall 包装）----
extern "C" unsigned char __fastcall sub_49ba58_134(void*);
extern "C" unsigned short __fastcall sub_49ba8f_134(void*);
