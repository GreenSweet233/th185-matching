#pragma once

// Batch125：19 个新匹配函数（临界区包装 / CFG 回调 / 错误码 / 成员校验 / 指针/字符辅助）。

#include <intrin.h>

// ---- 外部 helper ----
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
extern "C" __declspec(dllimport) int __stdcall CreateDirectoryW(const wchar_t*, void*);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" int* __cdecl err_slot_125();
extern "C" void __cdecl notify_zero_125();
extern "C" int* __cdecl slot_49f0f1_125();
extern "C" int __cdecl map_49f08b_125(int);
extern "C" void __cdecl seterr_49f0ce_125(unsigned long);
extern "C" void* __cdecl get_4a1a47_125();
extern "C" int __cdecl chk_49d33b_125(void*, int);
extern "C" int __cdecl sub_4a4b95_125();
extern "C" int __cdecl sub_4a32bd_125();
extern "C" int __cdecl sub_4a7c67_125(int, int, int);
extern "C" int __cdecl sub_49f003_125(int);
extern "C" int __cdecl sub_4a721b_125();
extern "C" int __cdecl sub_4a729b_125();
extern "C" void* __cdecl sub_4a0c5f_125();

// ---- 全局符号 ----
extern void* g_table_125[];
extern char g_arr_125[];
extern unsigned g_val_4d752c_125;
extern unsigned g_val_4d7a44_125;
extern unsigned g_mask_4c9330_125;

// ---- 成员函数用结构体 ----

// 0x00495A97：char 栈顶回退并校验。
struct StackChar125 {
    char* p;
    void pop_check(char c);
};

// 0x00495AC0：16 位栈顶回退并校验。
struct StackWord125 {
    unsigned short* p;
    void pop_check(unsigned short c);
};
