#pragma once
/**
 * 第 105 批：1 个 /O2 函数。
 *
 * | 地址 | 长度 | 形态 |
 * |---|---:|---|
 * | `0x00433870` | 162 | Owner105::reset：memset(this+0xc, 0, 0x1008) 后对 8 个 0x30 字节槽清 flags bit0 / value，返回 this |
 *
 * Owner105::reset 的二进制全展开、无回边；for 循环源经 /O2 也编译到同一串字节（P1 MATCH），但按 G3 的判据源码 loops=1 会报 loop_count_mismatch，所以源码同样展开写。
 */

extern "C" void* __cdecl memset(void*, int, unsigned int);

struct Slot105 {
    unsigned int flags;
    int value;
    char unknown[0x28];
};

struct Owner105 {
    char unknown_0[0xc];
    char buffer[0x1008];
    char unknown_1[0x34];
    Slot105 slots[8];
    Owner105* reset();
};