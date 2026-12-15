#pragma once

#include "Batch69.hpp"

/**
 * 第 70 批：manager flag 清除 + 链表遍历的第三个变体（0x417B70，53B，/O2）。
 * 与 Batch69 的 0x48A810 相同，但 key 字段在 this+0x96a0，因此多 4 字节 push disp。
 */

struct ClsProbe70 {
    char unknown_0[0x96a0];
    void* key;
    void disable();
};
