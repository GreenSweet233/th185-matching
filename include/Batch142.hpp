#pragma once

// Batch142：4 个新匹配函数（延迟缓冲分配 / 溢出校验分配 / 引用槽更新 / 类型表校验）。

struct Helper142C037 {
    int __thiscall get();
    void __thiscall set(int);
};

struct Obj142C037 {
    int f0;
    int f4;
    Helper142C037 h;
    char unknown_0[0x2d - 9];
    unsigned char flag;
    bool check(unsigned char idx);
};

extern "C" void* __cdecl get_49fc30_142();
extern "C" void* __cdecl malloc_49f003_142(unsigned);
extern "C" void __cdecl free_49f051_142(void*);
extern "C" int* __cdecl err_49f104_142();
extern "C" void* __cdecl calloc_4a0c02_142(unsigned, unsigned);
extern "C" void __cdecl sub_4a48cc_142(void*);
extern "C" void __cdecl sub_4a4b14_142(void*);
extern "C" void __cdecl sub_4a4949_142(void*);
extern "C" short* __cdecl get_4a1224_142();
