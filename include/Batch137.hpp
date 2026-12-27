#pragma once

// Batch137：4 个新匹配函数（环境块复制 / malloc / calloc / guard:cf 回调校验；0x49F051 已由 Batch124 匹配）。

// ---- 外部数据 / helper ----
extern void* g_4d7a68;

extern "C" __declspec(dllimport) void* __stdcall imp_4af04c_135();
extern "C" __declspec(dllimport) void __stdcall imp_4af048_135(void*);
extern "C" void* __cdecl sub_4a3633_135(const void*);
extern "C" void* __cdecl sub_49f003_135(unsigned);
extern "C" void* __cdecl sub_492e00_135(void*, const void*, unsigned);
extern "C" void __cdecl sub_49f051_135(void*);

extern "C" int* __cdecl sub_49f104_135();
extern "C" int __cdecl sub_49ee85_135();
extern "C" int __cdecl sub_49da5a_135(unsigned);
extern "C" __declspec(dllimport) void* __stdcall imp_4af0fc_135(void*, int, unsigned);

extern "C" void* __cdecl sub_49da87_135();
