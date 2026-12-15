#pragma once

/**
 * 第 56 批：1 个表分发 setter（| 地址 | 长度 | 形态 | flags | 逐字节 MATCH）。
 *
 * | 地址 | 长度 | 形态 | flags |
 * |---|---:|---|---|
 * | `0x004179B0` | 57 | 成员：index 非 0 时用 g_dispatch_table[index](this, v)，然后 value=v | /O2 |
 *
 * 布局：value 在 this+0x494，index 在 this+0x5e0，表在 0x4B5CF8（每个元素是
 * `void (__fastcall *)(void* self, int v)`，this 在 ecx、参数在 edx）。
 * 源写法 `if (index != 0) table[index](this, v); value = v;` 得到目标 57 字节
 * （两条路径各自写 value，与 /O2 的分支复制一致）。
 */

typedef void (__fastcall *DispatchFn56)(void* self, int v);

extern DispatchFn56 g_dispatch_table56_4b5cf8[];

struct DispatchTableProbe56 {
    char unknown_0[0x494];
    int value;
    char unknown_1[0x148];
    int index;
    void set(int v);
};
