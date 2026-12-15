#pragma once

/**
 * 第 65 批：U26 setter + flag 重置族 3 个带额外前置字段的变体（flags /O2）。
 *
 * | 地址 | 长度 | flags offset | 额外字段 |
 * |---|---:|---:|---|
 * | `0x00417E30` | 98 | 0x2a4 | previous=setter; setter=v |
 * | `0x00421510` | 108 | 0x238 | previous=current; current=v; zero=0 |
 * | `0x004704D0` | 108 | 0x234 | previous=current; current=v; zero=0 |
 *
 * 除额外前置语句外，保留 flags reset 源码关窍：
 * f10 volatile int；unsigned* flagSlot=&flags; unsigned cur=*flagSlot;
 * 分支内 f10=0; f18=0; *flagSlot=cur|1;；int 返回 v；尾部 f10/f14/fc=-1。
 */

struct U26CopyProbe65 {
    char p0[0x294];
    int fc;
    volatile int f10;
    int f14;
    int f18;
    unsigned flags;
    char p1[0x15c8];
    int setter;
    int previous;
    int update(int v);
};

struct U26CopyProbe65B {
    char p0[0x218];
    int previous;
    int current;
    int zero;
    char gap[4];
    int fc;
    volatile int f10;
    int f14;
    int f18;
    unsigned flags;
    int update(int v);
};

struct U26CopyProbe65C {
    char p0[0x218];
    int previous;
    int current;
    int zero;
    int fc;
    volatile int f10;
    int f14;
    int f18;
    unsigned flags;
    int update(int v);
};
