#pragma once

/**
 * 第 71 批：线程数组初始化循环（0x004923FC，60B，/O1）。
 * 遍历 g_entries_4d7338 的一个 0x18 字节项：helper_4927b1(p,0xfa0,0)
 * 返回 0 则 helper_492438 并返回 false；成功则 g_count_4d7350++。
 */

extern char g_entries_4d7338[];
extern int g_count_4d7350;
extern int helper_4927b1(void* p, int stackSize, int flags);
extern void helper_492438();

constexpr int kEntryStride = 0x18;
constexpr int kWorkerStackSize = 0xfa0;
