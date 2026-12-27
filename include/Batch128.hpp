#pragma once

// Batch128：8 个新匹配函数（7 个 CFG 查表回调包装 + 1 个网络模式全局交换）。

#include <intrin.h>

// ---- 外部 helper ----
extern "C" int __cdecl sub_4a0d8e_128(int, void*, void*, void*);
extern "C" __declspec(dllimport) int __stdcall imp_4af138_128();
extern "C" __declspec(dllimport) int __stdcall imp_4af12c_128(int);
extern "C" __declspec(dllimport) int __stdcall imp_4af134_128(int);
extern "C" __declspec(dllimport) int __stdcall imp_4af130_128(int, int);
extern "C" int* __cdecl err_slot_128();
extern "C" void __cdecl notify_zero_128();

// ---- 独立符号：用于阻止 /O1 把重复的相同地址常量 CSE 成寄存器复用 ----
// P1 屏蔽 ADDR32 重定位，各自对应目标中的固定地址。
extern char g_e11_a[];
extern char g_e11_b[];
extern char g_e11_c[];
extern char g_e51_a[];
extern char g_e51_b[];
extern char g_e51_c[];
extern char g_10e5_a[];
extern char g_10e5_b[];
extern char g_10e5_c[];
