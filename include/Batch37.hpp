#pragma once

/**
 * 第 37 批：错误校验族（3 个源码函数，7 个地址，全部 /O2）。
 *
 * | 地址 | 长度 | 形态 |
 * |---|---:|---|
 * | `0x004944E7`+`0x00495AEE`+`0x00495B09` | 27 | `if (f0 == 0) 报错 return false; return true;` |
 * | `0x0049CF87`+`0x0049CFA3` | 28 | 同上，字段在 +8 |
 * | `0x0049CFBF`+`0x0049CFE0` | 33 | 双字段校验（+0 / +0x18），共享错误块 |
 *
 * 同族三地址的机器码除 call rel32 外完全相同（重定位被屏蔽）→ 单个 witness 写多个地址。
 * 错误路径固定为：`*errno_slot() = 0x16; report_failure(); return false;`
 *
 * ★ 双字段校验的两个 `if` 都写完整的报错 + return false（不用 goto）：
 *   编译器把第二个 `je` 回跳到第一段错误块，这是共享错误块而不是循环。
 *   G3 的 `source_fully_unrolled` 会把它误判为循环（同 U21）。
 */

struct SingleSlot {
    int ptr;
    bool check();
};

struct Offset8Slot {
    int unknown_0[2];
    int ptr;
    bool check();
};

struct PairSlot {
    int first;
    int unknown_4;
    int unknown_8;
    int unknown_c;
    int unknown_10;
    int unknown_14;
    int second;
    bool check();
};

extern int* errno_slot();
extern void report_failure();
