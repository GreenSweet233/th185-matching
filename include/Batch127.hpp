#pragma once

// Batch127：6 个新匹配函数（解析成员 / switch 查表 / CFG 回调分发 / 成员回调 / 原子释放 / CFG 钩子遍历）。

#include <intrin.h>

// ---- 外部 helper ----
extern "C" void* __cdecl get_4a0cad_127();
extern "C" int __cdecl fallback_4a6c64_127(int);
extern "C" void __cdecl freem_127(void*);

// ---- 全局符号 ----
extern int g_4b2a34_127;
extern int g_4b2a38_127;
extern int g_4b2a3c_127;
extern int g_4b2a40_127;

// ---- 结构体 ----

// 0x0049CAAC：解析一个 16 位标记，命中 0x77 则前进 2 字节，否则调用 check()。
struct Parse127 {
    char unknown_00[8];
    unsigned short* p;      // +0x08
    char unknown_0c[0x20];
    unsigned char flag;     // +0x2c
    bool check(unsigned short w);
    void parse();
};

// 0x00493B79：条件检查通过后调用 +0x448 处子对象的 invoke。
struct Tail127 {
    void invoke(unsigned char code, void* ptr);
};

struct Runner127 {
    char unknown_00[0x18];
    int f18;                 // +0x18
    char unknown_1c[0x15];
    unsigned char f31;       // +0x31
    char unknown_32[0x416];
    Tail127 tail;            // +0x448
    bool check(int flag);
    bool go();
};
