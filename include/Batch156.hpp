#pragma once

// Batch156：2 个新匹配函数（noreturn 调用结尾的尾部 cc 计入 extent 后解 U22，/O2 /hotpatch /arch:IA32）。

extern "C" int __cdecl helper_49eec1_156(int, int, int);
extern "C" __declspec(noreturn) void __cdecl fatal_490268_156(int);
extern "C" __declspec(noreturn) void __cdecl fail_49474b_156(void* p);
