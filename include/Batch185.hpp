#pragma once

// Batch185: vtable slot target (.rdata vtable 0x4b84ec slot index 2).
// 1 address, v142 /MT /O2 /GS- /Oy-.
//
// 语义：活动性探测 —— 读取 Player 全局对象（0x4d7c3c）的 flags(+0x4809c)
// 与计数字段(+0x62c)，按区间/符号分派 act(1)/act(2)；
// 0x4ce68c 的 bit6/bit7 是各分派的允许开关。

struct VtSlot185A {
    char unknown_0[0x62c];
    int f62c;
    char unknown_630[0x4809c - 0x630];
    unsigned f4809c;
    void act(int n);
    int probe();
};
