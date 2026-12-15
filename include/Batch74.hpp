#pragma once

/**
 * 第 74 批：静态初始化保护（0x004A3275，72B，/O2）。
 * 若 g_4d7a4c 已置位直接返回 true；否则写入三个全局指针目标，
 * 调 helper_49fb96() 后再调 helper_4a30c1(-3, 1, h, &g_4d7a44)，最后置位。
 */

extern bool g_4d7a4c;
extern int* g_4d7a44;
extern int* g_4d7a40;
extern int* g_4d7a3c;
extern char g_4c8db8;
extern char g_4c90e0;
extern char g_4c8fd8;
extern int helper_49fb96();
extern void helper_4a30c1(int, int, int, void*);

constexpr int kInitState = -3;
