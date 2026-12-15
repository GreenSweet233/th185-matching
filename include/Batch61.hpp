#pragma once

/**
 * 第 61 批：1 个 bool 位域检查 + 二参 helper（| 地址 | 长度 | 形态 | flags | 逐字节 MATCH）。
 *
 * | 地址 | 长度 | 形态 | flags |
 * |---|---:|---|---|
 * | `0x0049443F` | 31 | 成员：bool bit=flags&0x20；bit 为真则 flags|=0x80；return helper(8,0) | /O2 |
 *
 * 关键（U27 近失配转 MATCH）：必须先把位测试存成 bool 局部（`bool bit=flags&0x20`）
 * 再 `if (bit)`，才会生成目标 `mov eax,edx; shr eax,5; test al,1` 的移位测试形态；
 * 直接写 `if (flags & 0x20)` 只生成 25 字节的 `test flags,0x20`。
 */

struct BitFlagProbe61 {
    char unknown_0[0x20];
    unsigned flags;
    bool check();
};

extern bool __stdcall helper_49427a(int first, int second);
