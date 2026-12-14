#pragma once

#include <xmmintrin.h>
/**
 * 第 45 批：2 个自由函数（逐字节 MATCH）。
 *
 * | 地址 | 长度 | 形态 | flags |
 * |---|---:|---|---|
 * | `0x00404920` | 8 | `__vectorcall __m128`：`andps xmm0,[mask]` | /O2 |
 * | `0x0049EDF1` | 11 | `_InterlockedExchange(&g, 1)` 并返回旧值 | /O1 |
 *
 * 要点：
 * - `0x00404920` 的 `andps xmm0, [mem]` 来自 `_mm_and_ps(v, g_mask)`；
 *   参数/返回值都在 xmm0 → `__vectorcall`。
 * - `0x0049EDF1`：/O1 才生成 `xor eax,eax; mov ecx,imm; inc eax; xchg [ecx],eax`；
 *   /O2 是 `mov eax,1` + `mov ecx`（13 字节）。`_InterlockedExchange` 的声明要与 clang builtin 同签名。
 */

extern __m128 g_mask4BCB60;
extern long g_4D7504;
