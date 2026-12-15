#pragma once

/**
 * 第 76 批：线程创建包装（0x00492677，75B，/O1）。
 * g_4af124(arg,0,0x800) 成功即返回；失败且 GetLastError==0x57 时，
 * helper_49efc9(arg,&g_4b03e4,7) 非 0 再调用 g_4af124(arg,0,0)。
 */

extern char g_4b03e4;
extern void* (__stdcall *g_4af124)(void* arg, unsigned flags, unsigned size);
extern unsigned (__stdcall *g_4af098)();
extern int helper_49efc9(void* arg, void* table, int count);

constexpr unsigned kThreadStackSize = 0x800;
constexpr unsigned kErrorAlreadyExists = 0x57;
constexpr int kThreadTableCount = 7;
