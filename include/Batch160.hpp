#pragma once

// Batch160：0x00492290（20 字节，/MT /O2 /GS- /Oy-）的状态计数器递减守卫。
// 目标从 0x492290 起 20 字节；此前 3 字节属前一个函数栈帧，此后 5 字节
// call 0x49EF20 + cc 为链接器冷块/填充。

extern "C" void* __cdecl get_491512_160();

void __cdecl dec_92290_160();
