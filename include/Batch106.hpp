#pragma once
/**
 * 第 106 批：0x00441280，AngleBox106::normalize（136 字节，/O2）。
 * 成员函数（this 在 ecx），两个 float 参数 unused/in 走 xmm0/xmm1（__vectorcall）。
 * 两次把角度 a 归一到 (-PI, PI]（各自用独立计数器 n/m，最多 0x20 次），最后写 this->field28。
 * 常量在 cpp 的匿名 namespace 里（同 Batch22 约定：放 hpp 会被成员分支重复带入而 C2872）。
 */

struct AngleBox106 {
    char unknown[0x28];
    float field28;
    void __vectorcall normalize(float unused, float in);
};
