#pragma once

/**
 * 第 57 批：1 个带返回值的槽位 setter（| 地址 | 长度 | 形态 | flags | 逐字节 MATCH）。
 *
 * | 地址 | 长度 | 形态 | flags |
 * |---|---:|---|---|
 * | `0x00440C20` | 21 | 成员：flags|=1，values[idx]=value，并 return value | /O2 |
 *
 * 这是 U27 近失配：void 版本 21 字节，但 idx 走 eax、value 走 edx，与目标相反
 * （目标 idx=edx、value=eax）。把返回值从 void 改为 `int` 并在结尾 `return value;` 后，
 * /O2 把 value 放在 eax、idx 放在 edx，恰好逐字节 MATCH。
 */

struct SlotSetProbe57 {
    char unknown_0[0x54];
    int values[4];
    int flags;
    int set(int idx, int value);
};
