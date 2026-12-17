#pragma once
/**
 * 第 107 批：2 个 /O2 函数，同一 Cls460 布局的两个成员。
 *
 * | 地址 | 长度 | 形态 |
 * |---|---:|---|
 * | `0x00460740` | 89 | `Cls460::proc`：__vectorcall 成员（this 在 ecx，unused/a/b 走 xmm0/xmm1/xmm2）。a/b 各 ×128 取整存 int f62c/f630，再 ×0.0078125 存 float f620/f624，最后调用成员 helper。 |
 * | `0x004607a0` | 84 | `Cls460::helper`：this 在 ecx、一个 int 参数在栈。[+0x754]/[+0x854]/[+0x954]/[+0xa54]=1，然后 loop 12 次把 [+0xb54 + i*0x100]=1。 |
 *
 * 常量 128.0f (0x4bc904) / 0.0078125f (0x4bc68c) 是 .rdata 实测。
 */

struct Cls460 {
    char unknown0[0x620];
    float f620;
    float f624;
    char unknown1[4];
    int f62c;
    int f630;
    char unknown2[0x754 - 0x634];
    int f754;
    char unknown3[0x854 - 0x758];
    int f854;
    char unknown4[0x954 - 0x858];
    int f954;
    char unknown5[0xa54 - 0x958];
    int fa54;
    char unknown6[0xb54 - 0xa58];
    int grid[12][0x40];
    void helper(int arg);
    void __vectorcall proc(float unused, float a, float b);
};