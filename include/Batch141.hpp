#pragma once

// Batch141：8 个新匹配函数（栈槽回读 / 延迟分配 / 错误模式分派）。

struct Stack141A {
    char unknown_0[0x6c];
    int pos;
    bool read(int* value);
    bool read2(int* value);
};

struct Stack141B {
    char unknown_0[0x54];
    int pos;
    bool read(int* value);
    bool read2(int* value);
};

struct Helper141B564 {
    void init(void**);
};

struct Obj141B564 {
    void* ptr;
    void* ensure();
};

struct Obj1415F14 {
    char unknown_0[8];
    void* f8;
    int f0c;
    char unknown_1[4];
    unsigned char f14;
    int assign(int value);
};

struct Helper141D {
    int __thiscall get();
};

struct Typed141A {
    char unknown_0[0x40];
    int tag;
    char unknown_1[0x6c - 0x44];
    int pos;
    bool write(int arg0, int arg1);
};

struct Typed141B {
    char unknown_0[0x40];
    int tag;
    char unknown_1[0x54 - 0x44];
    int pos;
    bool write(int arg0, int arg1);
};

extern "C" int* __cdecl sub_49f104_141();
extern "C" void __cdecl sub_49d79d_141();
extern "C" void* __cdecl sub_4a0c02_141(unsigned, unsigned);
extern "C" void __cdecl sub_49f051_141(void*);
extern "C" void __cdecl sub_495ee0_141();
extern "C" int __cdecl sub_495f8f_141(void*, int, void*);
