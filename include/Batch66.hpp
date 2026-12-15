#pragma once

/**
 * 第 66 批：U26 setter + flag 重置族另一处带额外前置字段的变体（0x0046B8E0，96B，/O2）。
 * 布局：current=this+0x18，previous=0x1c，zero=0x20，gap=0x438，fc=0x45c，
 * f10(volatile)=0x460，f14=0x464，f18=0x468，flags=0x46c。
 * 源码：previous=current; current=v; zero=0; 然后沿用 Batch64 的 flag reset 关窍。
 */

struct U26CopyProbe66 {
    char p0[0x18];
    int current;
    int previous;
    int zero;
    char gap[0x438];
    int fc;
    volatile int f10;
    int f14;
    int f18;
    unsigned flags;
    int update(int v);
};
