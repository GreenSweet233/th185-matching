#pragma once

/**
 * 第 47 批：2 个成员函数（| 地址 | 长度 | 形态 | flags | 逐字节 MATCH）。
 *
 * | 地址 | 长度 | 形态 | flags |
 * |---|---:|---|---|
 * | `0x00423FC0` | 61 | 成员：在 int 数组里查找值，找到返回 1 | /O2 |
 * | `0x00428320` | 137 | 成员：两个 6-float 向量相加，并把第 2..5 个 float 转成 4 个 byte | /O2 |
 *
 * 要点：
 * - `0x00423FC0`：`int n = count; for (int i = 0; i < n; ++i) ...` 让 `count` 先读进 esi、
 *   下标从 `xor edx,edx` 开始；先写 `if (count <= 0) return 0;` 会差 1 条指令。
 * - `0x00428320`：6 个 float 的加必须**手写 6 句**（源里的 for 会被完全展开，G3 会报
 *   源码 2 个循环 vs 二进制 1 条回边）；只有字节转换保留 `for (i = 0; i < 4; ++i)`。
 */

struct SearchList47 {
    char unknown_0[0x90];
    int items[17];
    int count;
    int contains(int v);
};

struct VecSix47 {
    float v[6];
    unsigned char bytes[4];
    VecSix47* add(VecSix47* out, const VecSix47* other);
};
