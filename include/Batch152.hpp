#pragma once

// Batch152：1 个新匹配函数（switch 跳转表分派成员，/O1）。

struct Disp152 {
    char unknown_0[0x40];
    int kind;
    bool dispatch();
    bool call_c109(int);
    bool call_bf08(int, int);
    bool call_bea8();
    bool call_bd8e();
};
