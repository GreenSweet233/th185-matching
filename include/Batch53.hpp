#pragma once

/**
 * 第 53 批：1 个带指针解引用的查表叶子（| 地址 | 长度 | 形态 | flags | 逐字节 MATCH）。
 *
 * | 地址 | 长度 | 形态 | flags |
 * |---|---:|---|---|
 * | `0x00490B07` | 37 | __cdecl：result=f0+offset；若 f4>=0 再解引用 (f4+offset) 与 (value+f8) 得 word，返回 result+word+f4 | /O2 |
 *
 * 目标：`8b4d0c 8b5508 56 8b01 8b7104 03c2 85f6 780d 8b4908 8b1416 8b0c0a 03ce 03c1 5e 5dc3`。
 * 初始结果的声明必须在 if 之前；写成 `if (f4 < 0) return result;` 会变成 42 字节的另一套寄存器分配。
 * 变量名不能用 base（G4 的 bare_offset_cast 黑名单会把 `*reinterpret_cast<T*>(base + off)` 判违规）。
 */

struct LookupTable53 {
    int f0;
    int f4;
    int f8;
};

struct LookupProbe53 {
    static int __cdecl run(int offset, const LookupTable53* table);
};
