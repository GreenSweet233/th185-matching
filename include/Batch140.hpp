#pragma once

// Batch140：3 个新匹配函数（RAII Guard 局部对象 + 内联析构还原线程状态标志）。

extern int g_4d7a48;

extern "C" __declspec(dllimport) int __stdcall imp_4af05c_140();
extern "C" __declspec(dllimport) int __stdcall imp_4af060_140();
extern "C" int __cdecl sub_494650_140(void*, int, int);
extern "C" int __cdecl sub_4a6ca9_140(void*, int, int, int, int, int, int, int, int);
