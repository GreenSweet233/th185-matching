#pragma once

/**
 * 第 75 批：CRT 线程启动包装函数家族（0x4926C2 / 0x4926FD / 0x492738 /
 * 0x492773 / 0x4927B1）。
 *
 * 模式：helper_4925d7(slot, &data1, &data2, &data1) 返回函数指针 p；
 * p 非空时调 g_4af2e4_*(p, args...) 再 call p()；否则走各自的失败函数。
 */

extern char g_4b03f4;
extern char g_4b03fc;
extern char g_4b0408;
extern char g_4b0410a;
extern char g_4b0410b;
extern char g_4b0418;
extern char g_4b0420a;
extern char g_4b0420b;
extern char g_4b042c;
extern char g_4b0434a;
extern char g_4b0434b;
extern char g_4b0440;
extern char g_4b0448a;
extern char g_4b0448b;

extern void (*g_4af138)();
extern void (__stdcall *g_4af12c)(void*);
extern void (__stdcall *g_4af130)(void*, void*);
extern void (__stdcall *g_4af134)(void*);
extern void (__stdcall *g_4af1b4)(void*, void*);
extern void (__thiscall *g_4af2e4_1)(void* self, void* a);
extern void (__thiscall *g_4af2e4_2)(void* self, void* a, void* b);
extern void (__thiscall *g_4af2e4_3)(void* self, void* a, void* b, void* c);
extern void* helper_4925d7(int slot, void* b, void* c, void* d);

constexpr int kSlot4926c2 = 0;
constexpr int kSlot4926fd = 1;
constexpr int kSlot492738 = 2;
constexpr int kSlot492773 = 3;
constexpr int kSlot4927b1 = 4;
