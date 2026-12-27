#pragma once

// Batch135：2 个新匹配函数（64 位倒计时/环形回调成员 + 引用计数指针槽赋值）。

// ---- 外部 helper ----
extern int g_4d752c;
extern "C" void __cdecl sub_4a4b14_135(int);
extern "C" void __cdecl sub_4a4949_135(int);
extern "C" void __cdecl sub_4a48cc_135(int);

// ---- 结构体 ----

// 0x0049CEF7：+0 为环形缓冲指针；+8/+0x10 为两个 64 位无符号值。
struct Other135 {
    int back(unsigned short ch);
};

struct C135 {
    Other135* ring;
    char gap4[4];
    unsigned long long start;
    unsigned long long cur;
    void step(unsigned short ch);
};
