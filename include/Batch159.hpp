#pragma once

// Batch159：0x00490B8B（9 字节，/O2）与 0x00490B94（5 字节，/O2 /hotpatch /arch:IA32）。
// 前者取状态对象 +0x14 指针；后者是 noreturn 失败入口 0x49EBA2 的尾跳 thunk。

extern "C" void* __cdecl get_491512_159();
extern "C" __declspec(noreturn) void __cdecl abort_49eba2_159();

void* __cdecl get_90b8b_159();
void __cdecl tail_90b94_159();
