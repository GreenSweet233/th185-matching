#pragma once

/**
 * 第 73 批：静态初始化调用序列（0x0049E665，55B，/O1）。
 * 两个全局对象各调用一次 init(fn)，再释放两个全局指针（cdecl）。
 */

extern void fn_49e62a();
extern void fn_49e645();
extern void helper_49e4fd(void* p);
extern void helper_49e52c(void* p);
