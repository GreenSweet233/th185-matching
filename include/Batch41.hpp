#pragma once

/**
 * 第 41 批：2 个自由函数。
 *
 * | 地址 | 长度 | 形态 | flags |
 * |---|---:|---|---|
 * | `0x004025C0` | 46 | 句柄非 -1 时关闭；再按标志关第二个句柄并递减计数 | /O2 |
 * | `0x00490383` | 49 | 局部 0x44 字节缓冲：memset → 取输入状态 → 按位返回 | /O1 |
 *
 * 要点：
 * - `0x004025C0`：两个间接调用都是 `__stdcall`（调用后无清栈）；`--g_counter` 生成 `dec byte [mem]`。
 * - `0x00490383`：`/O1` 才有 `push 0xa / pop eax` 与 `c9`（leave）；局部缓冲 0x44 字节，
 *   状态字节在 +0x2c、结果字在 +0x30。
 */

extern int g_handle_value;
extern void (__stdcall *g_close_handle1)(int);
extern unsigned char g_flag_529FF6;
extern void (__stdcall *g_close_handle2)(void*);
extern unsigned char g_counter_529FEA;
extern void (__stdcall *g_read_input)(void*);
