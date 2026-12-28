#pragma once

// Batch157：0x004927F8（29 字节，/O2 /GS- /Oy-）的 bounded 源模型。
// 状态对象 +0x4 的回调指针非空时，先经全局 __thiscall 指针调用，再直接调用；
// 之后走 noreturn 失败处理 0x49EBA2；目标尾部的 0xcc 为 U22 尾部填充。

extern "C" void* __cdecl get_491512_157();
extern void (__thiscall *g_4af2e4_157)(void* self);
extern "C" __declspec(noreturn) void __cdecl abort_49eba2_157();

void __cdecl run_927f8_157();
