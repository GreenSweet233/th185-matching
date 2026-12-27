#pragma once

// Batch126：10 个新匹配函数（临时结构体转发 / 惰性字段读取 / 错误标志 / 表查找 / CFG 钩子 / 位图置位）。

// ---- 外部 helper（P1 屏蔽调用重定位） ----
extern "C" int* __cdecl err_slot_126();
extern "C" void __cdecl sub_4997ea_126(int, void*);
extern "C" void __cdecl sub_49b4be_126(int, void*);
extern "C" void* __cdecl get_49fad9_126();
extern "C" void __cdecl init_49fd2b_126(void*, unsigned*);

// ---- 全局符号 ----
extern int g_count_126;

// ---- 结构体 ----

// 0x004A2C81：设置错误标志并返回 0x22。
struct ErrorFlag126 {
    char unknown_00[0xc];
    int f0c;             // +0x0c
    char unknown_10[4];
    unsigned char f14;   // +0x14
    int fail(int x);
};

// 0x0049CD75：位图置位成员函数。
struct BitMap126 {
    char unknown_00[0x10];
    unsigned char* get();
    void set(unsigned short i);
};
