#pragma once

/**
 * 第 58 批：1 个四段 bool 分支函数（| 地址 | 长度 | 形态 | flags | 逐字节 MATCH）。
 *
 * | 地址 | 长度 | 形态 | flags |
 * |---|---:|---|---|
 * | `0x0048F795` | 57 | __cdecl bool：flag==0 时置全局字节；依次调用 f1/f2/f3，失败走 f4(0) 后返回 false | /O1 |
 *
 * 关键：全局字节必须是 volatile 才有目标的 branch（`jne +7; mov byte [0x4d6f88],1`），
 * 否则 /O2 会折成条件传送。并且只有 /O1 保留目标逐分支的 `xor al,al; ret` / `b001; ret`
 * 布局（/O2 会合并早退并产生 `add esp,4` 而不是 `pop ecx`）。
 */

extern volatile unsigned char g_4d6f88;
extern void __cdecl f1_490084();
extern bool __cdecl f2_49117e();
extern bool __cdecl f3_49eb60();
extern void __cdecl f4_49119d(int code);

bool __cdecl BootOkProbe58(int flag);
