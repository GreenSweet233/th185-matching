#pragma once

// Batch154：1 个新匹配函数（分配重试入口的带帧尾跳 thunk，/O2）。

// 目标 0x0048F6E1（分配重试循环，Batch141Rev6 已匹配）。
extern "C" void* __cdecl malloc_retry_48f6e1_141rev6(unsigned size);
