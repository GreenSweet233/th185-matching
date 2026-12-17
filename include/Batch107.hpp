#pragma once
/**
 * 第 107 批：0x00460740，Cls460::proc（89 字节，/O2）。
 * __vectorcall 成员（this 在 ecx，unused/a/b 三个 float 走 xmm0/xmm1/xmm2）。
 * 先把 a、b 各乘 128 取整存到 int 字段 f62c/f630，再乘 0.0078125 存回 float f620/f624，最后调用成员 helper。
 * 常量 128.0f (0x4bc904) / 0.0078125f (0x4bc68c) 是 .rdata 实测。
 */

struct Cls460 {
    char unknown0[0x620];
    float f620;
    float f624;
    char unknown1[4];
    int f62c;
    int f630;
    char unknown2[0x124];
    void helper(int arg);
    void __vectorcall proc(float unused, float a, float b);
};