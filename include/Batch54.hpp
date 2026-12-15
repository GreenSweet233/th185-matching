#pragma once

/**
 * 第 54 批：1 个最小值查找成员（| 地址 | 长度 | 形态 | flags | 逐字节 MATCH）。
 *
 * | 地址 | 长度 | 形态 | flags |
 * |---|---:|---|---|
 * | `0x0041F860` | 54 | 成员：helper() 后从 count 个 int 中取最小非零数，初值 99999 | /O2 |
 *
 * 目标：`56 57 8bf9 e8... 8bb7400a0000 b89f860100 85f6 7e1b 8d8f440e0000 6690 ...`
 * 要点：
 * - helper 必须只声明不定义（或不在同一 TU 定义），否则 /O2 会内联空函数并删掉 call。
 * - 条件写成 `if (best > v && v != 0) best = v;`（先比较再测 v），才得到 cmp/jle/test/cmovne
 *   与目标完全一致的 54 字节；写成 `if (v != 0 && v < best)` 字节不同（54 vs 54 但 cmp 次序逆）。
 * - 初值 99999 = 0x1869f；count 在 this+0xa40，数组在 this+0xe44（0x400 的间隔）。
 */

struct MinFinderProbe54 {
    char unknown_0[0xa40];
    int count;
    char unknown_1[0x400];
    int values[1];
    void helper();
    int findMin();
};
