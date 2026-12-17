#pragma once

/**
 * 第 113 批：v142 逐字节 MATCH 的 3 个 dispatch setter（Batch7 同族）。
 * function_extent 修正（AGENTS.md 附录 C 多方交叉验证）使这三个函数的 extent
 * 从 52/100/87 正确截断为 45/45/45，解决了 U24 边界问题。
 *
 * | 地址 | 长度 | 函数 |
 * |---|---:|---|---|
 * | 0x004312A0 | 45 | DispatchModeThree112::apply() dispatch(state=3) + refresh() 尾调 |
 * | 0x004312D0 | 45 | DispatchModeTwo112::apply() dispatch(state=2) + refresh() 尾调 |
 * | 0x00448070 | 45 | DispatchModeFour112::apply() dispatch(state=4) + refresh() 尾调 |
 */

typedef void (__fastcall *DispatchFn113)(void*, int);
extern "C" DispatchFn113 g_dispatch_table_4b5cf8[];

struct DispatchModeThree112 {
    char unknown_0[0x494];
    int state;
    char unknown_1[0x148];
    unsigned slot;
    char unknown_2[0x3d0];
    void refresh();
    void apply();
};

struct DispatchModeTwo112 {
    char unknown_0[0x494];
    int state;
    char unknown_1[0x148];
    unsigned slot;
    char unknown_2[0x3d0];
    void refresh();
    void apply();
};

struct DispatchModeFour112 {
    char unknown_0[0x494];
    int state;
    char unknown_1[0x148];
    unsigned slot;
    char unknown_2[0x3d0];
    void refresh();
    void apply();
};