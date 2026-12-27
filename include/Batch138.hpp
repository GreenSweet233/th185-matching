#pragma once

// Batch138：1 个新匹配函数（realloc 封装：空指针→malloc / 0→free / 溢出→ENOMEM / HeapReAlloc 重试）。

extern void* g_4d7a68;

extern "C" int* __cdecl sub_49f104_138();
extern "C" int __cdecl sub_49ee85_138();
extern "C" int __cdecl sub_49da5a_138(unsigned);
extern "C" void* __cdecl sub_49f003_138(unsigned);
extern "C" void __cdecl sub_49f051_138(void*);
extern "C" __declspec(dllimport) void* __stdcall imp_4af180_138(void*, int, void*, unsigned);
