#pragma once

/**
 * 第 64 批：U26 setter + 标志重置族的 7 个 clean 变体转 MATCH（flags /O2）。
 *
 * | 地址 | 长度 | flags offset | setter offset |
 * |---|---:|---:|---:|
 * | `0x0045E050` | 65 | 0x1c | 0x1f4 |
 * | `0x0046B940` | 83 | 0x46c | 0x20 |
 * | `0x0041C9D0` | 86 | 0x1cc | 0x1250 |
 * | `0x0041FAF0` | 86 | 0x1cc | 0xe48 |
 * | `0x00433C00` | 86 | 0xc0 | 0xac |
 * | `0x0044CDC0` | 86 | 0x158 | 0x17c |
 * | `0x0045D0F0` | 86 | 0xf8 | 0x134 |
 *
 * 共同关窍：
 * - setter 参数存 [ecx+S]；flags 在 F；阈值字段 fc=F-0x10、f10=F-0xc（volatile）、
 *   f14=F-8、f18=F-4；
 * - `f10` 必须 `volatile int`，保留重复的 [ecx+0x10]=0 store（目标有两份）；
 * - 返回类型 int + `return v;` 才让 flags 走 edx（与目标一致）；
 * - 条件读必须经局部指针 + local cur，才会把 load flags 放在 setter store 之后；
 * - 分支内语句顺序必须 `f10=0; f18=0; *flagSlot=cur|1;` 才得目标 store 次序。
 */

struct SetterResetProbe64 {
    char unknown_0[0xc];
    int fc;
    volatile int f10;
    int f14;
    int f18;
    unsigned flags;
    char unknown_1[0x1d4];
    int f1f4;
    int update(int v);
};

struct SetterResetProbe64B {
    char unknown_0[0x20];
    int setter;
    char unknown_1[0x438];
    int fc;
    volatile int f10;
    int f14;
    int f18;
    unsigned flags;
    int update(int v);
};

struct SetterResetProbe64C {
    char unknown_0[0x1bc];
    int fc;
    volatile int f10;
    int f14;
    int f18;
    unsigned flags;
    char unknown_1[0x1080];
    int setter;
    int update(int v);
};

struct SetterResetProbe64D {
    char unknown_0[0x1bc];
    int fc;
    volatile int f10;
    int f14;
    int f18;
    unsigned flags;
    char unknown_1[0xc78];
    int setter;
    int update(int v);
};

struct SetterResetProbe64E {
    char unknown_0[0xac];
    int setter;
    int fc;
    volatile int f10;
    int f14;
    int f18;
    unsigned flags;
    int update(int v);
};

struct SetterResetProbe64F {
    char unknown_0[0x148];
    int fc;
    volatile int f10;
    int f14;
    int f18;
    unsigned flags;
    char unknown_1[0x20];
    int setter;
    int update(int v);
};

struct SetterResetProbe64G {
    char unknown_0[0xe8];
    int fc;
    volatile int f10;
    int f14;
    int f18;
    unsigned flags;
    char unknown_1[0x38];
    int setter;
    int update(int v);
};
