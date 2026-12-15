#pragma once

/**
 * 第 60 批：1 个 lazy-init 二选一 helper + 零值判断（| 地址 | 长度 | 形态 | flags | 逐字节 MATCH）。
 *
 * | 地址 | 长度 | 形态 | flags |
 * |---|---:|---|---|
 * | `0x0048F92E` | 45 | __cdecl：g==-1 时 helper1(value)，否则 helper2(&g,value)；helper 返回 0 则返回 value，否则 0 | /O1 /arch:IA32 |
 *
 * 关键：按 g==-1 正序写两个 return（helper1 分支在前），/O1 /arch:IA32 得到目标
 * `jne +7; call helper1; jmp; push &g; call helper2; pop ecx` 布局和 `neg;sbb;not;and`
 * 零值判断（value 返回 ↔ 0）。注意 /O1（默认 arch）只有 48 字节并走 cmovne。
 */

extern int g_4d6f8c;
extern int __cdecl helper1_49e998(int value);
extern int __cdecl helper2_49ea04(int* state, int value);

int __cdecl LazyChooseProbe60(int value);
