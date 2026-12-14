#pragma once

/**
 * 第 30 批：角度归一化 —— 写回外部指针。
 *
 * 共享常量（与 Batch22 同）：
 * ```
 * 0x4BC81C =  3.1415927410125732f   (+PI)
 * 0x4BC850 =  6.2831854820251465f   (2PI)
 * 0x4BCA34 = -3.1415927410125732f   (-PI)
 * ```
 *
 * ## 与 Batch22 的区别
 *
 * 归一化核心相同（`old = n` 先行、`if (old > 0x20) break`），但输出目标是**外部指针**：
 *
 * | 地址 | 长度 | 输入 | 输出 |
 * |---|---:|---|---|
 * | `0x00463D30` | 95 | `*in`（`[ebp+0xC]`）+ `this->value` | `*out`（`[ebp+8]`），`ret 8` |
 * | `0x004049B0` | 92 | `xmm2` + `this->value` | `*out`，`ret 4` |
 * | `0x004670D0` | 92 | `xmm2` * `this->value` | `*out`，`ret 4` |
 *
 * ## ★★ 两条关键
 *
 * ### 1. `float a = ...` 必须声明在 `int n = 0;` 之前
 *
 * 顺序反了，计数器会落到 `edx`（目标用 `ecx`）：
 *
 * | 声明顺序 | 计数器寄存器 |
 * |---|---|
 * | `int n = 0; float a = ...;` | `edx` ✗ |
 * | **`float a = ...; int n = 0;`** | **`ecx` ★** |
 *
 * ### 2. `0x004049B0` / `0x004670D0` 的 `__vectorcall` 签名
 *
 * `in` 在 `xmm2` → 前面要有 2 个未用的 float（占 xmm0/xmm1）；
 * `out` 在 `[ebp+8]` + `ret 4` → 只有 1 个栈参数；
 * `this` 占 `ecx` → 需要另一个整数参数占 `edx`，`out` 才落栈。
 *
 * 因此：`(float u0, float u1, float in, int x, float* out)`。
 */

struct AngleOut {
    float value;   ///< +0x00

    void store_normalized(float* out, float* in);
    void __vectorcall store_add_normalized(float u0, float u1, float in, int x, float* out);
    void __vectorcall store_mul_normalized(float u0, float u1, float in, int x, float* out);
};
