#pragma once

// Batch129：4 个新匹配函数（switch 成员两连 / 槽位重建成员 / 查表长度返回）。

extern "C" int __cdecl sub_495f8f_129(int*, int, int);
extern "C" unsigned __cdecl sub_4a8ba5_129(void*, unsigned, unsigned, unsigned);

// 0x0049C085：kind 分支 + 检查/自增。
struct Eval129A {
    char unknown_00[0x28];
    int kind;                // +0x28
    char unknown_2c[2];
    unsigned char flag2e;    // +0x2e
    char unknown_2f[0x11];
    int f40;                 // +0x40
    char unknown_44[0x2c];
    int f70;                 // +0x70
    bool chk();
    bool t2();
    bool t3();
    bool run();
};

// 0x0049C0C7：同型另一布局。
struct Eval129B {
    char unknown_00[0x28];
    int kind;                // +0x28
    char unknown_2c[4];
    unsigned char flag30;    // +0x30
    char unknown_31[0x17];
    int f48;                 // +0x48
    char unknown_4c[0xc];
    int f58;                 // +0x58
    bool chk();
    bool t2();
    bool t3();
    bool run();
};

// 0x00495F50：带 0x14 标志位的槽对象。
struct Slot129 {
    char unknown_00[8];
    int f08;                 // +0x08
    int f0c;                 // +0x0c
    char unknown_10[4];
    unsigned char flag;      // +0x14
    void clear();
    int f(int n);
};
