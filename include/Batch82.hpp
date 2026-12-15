#pragma once

/**
 * 第 82 批：固定容量队列的 pop（0x00421CF0，40B，/O2）。
 * 数组 0x80 个 int，count 在 +0x200；弹出首元素并把后续元素左移一格。
 */

struct Cls82 {
    int values[0x80];
    int count;
    int pop();
};
