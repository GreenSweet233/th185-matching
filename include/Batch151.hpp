#pragma once

// Batch151：1 个新匹配函数（switch 跳转表分派成员，/O1 /hotpatch /arch:IA32）。

struct Disp151 {
    char unknown_0[0x48];
    int kind;
    bool dispatch();
    bool call_c151(int);
    bool call_bf6a(int, int);
    bool call_bed8();
    bool call_bda6();
};
