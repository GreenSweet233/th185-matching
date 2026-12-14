#pragma once

/**
 * 第 43 批：3 个自由函数（全部 /O2，逐字节 MATCH）。
 *
 * | 地址 | 长度 | 形态 |
 * |---|---:|---|
 * | `0x00404D20` | 44 | `__stdcall`：按 idx 取 24 字节表项，回调后递减计数数组 |
 * | `0x00408450` | 35 | 管理员对象两次成员调用（局部指针跨调用保存）|
 * | `0x0048FBE1` | 40 | 四个 `__stdcall` 函数指针调用，末参为嵌套调用结果 |
 *
 * 要点：
 * - `0x00404D20`：`lea eax,[esi+esi*2]; lea eax,[eax*8+base]` 来自 `&g_entries[idx]`
 *   （24 字节步长）；两个全局数组与标志都是字节/数组。
 * - `0x00408450`：先把全局管理员指针拷进局部 `p`，两次调用间编译器才留在 ecx。
 * - `0x0048FBE1`：`call [0x4AF19C]` 的返回值作为下一次调用的实参。
 */

extern int g_handle_value_404D20;
extern void (__stdcall *g_release_entry)(void*);
extern unsigned char g_entry_enabled;
extern void (__stdcall *g_api1)(int);
extern void (__stdcall *g_api2)(void*);
extern unsigned (__stdcall *g_api3)(unsigned);
extern void (__stdcall *g_api4)(unsigned);
