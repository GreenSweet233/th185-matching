#pragma once

/**
 * 第 72 批：全局数组清理循环（0x00492438，47B，/O1）。
 * count = g_count_4d7350；从 g_entries_4d7320 + count*0x18 向前逐个
 * 调用 __stdcall 函数指针 g_release_4af0dc，同时递减全局 count。
 */

extern char g_entries_4d7320[];
extern int g_count_4d7350;
extern void (__stdcall *g_release_4af0dc)(void*);

constexpr int kEntrySize = 0x18;
