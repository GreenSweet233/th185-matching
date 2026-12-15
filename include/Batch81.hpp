#pragma once

/**
 * 第 81 批：金额/计数加值并钳位（0x00441550，39B，/O2）。
 * 字段在 +0x4C；加值为 v/10，结果 >= 1,000,000,000 时钳位到 999,999,999。
 */

struct Cls81 {
    char unknown_0[0x4c];
    unsigned field;
    void add(unsigned v);
};
