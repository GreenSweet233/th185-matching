#pragma once

// Batch133：6 个新匹配函数（成员构造/遍历 helper/成员返回偏移/strcmp 内联/
// 异常记录检查/fastfail 终止）。

// ---- 外部 helper ----
extern "C" int* __cdecl sub_491512_133();

extern "C" __declspec(dllimport) int __stdcall imp_4af168_133(int);
extern "C" int __cdecl sub_49d5f1_133(int, unsigned int, int);
extern "C" __declspec(dllimport) void* __stdcall imp_4af19c_133(unsigned int);
extern "C" __declspec(dllimport) void __stdcall imp_4af16c_133(void*);

// ---- 结构体 ----

// 0x0049376E：0x448 字节对象（前 0x18 字段 + 尾部 0x430 间隔 + +0x448）。
struct S76e {
    int f0;
    int f4;
    int f8;
    int gap_c;
    int f10;
    int f14;
    char gap[0x430];
    int f448;
    void initBase();
    S76e* init(int* p, int arg2, int arg3, int arg4, int arg5, int arg6);
};

// 0x004935DE：+0x404 偏移成员 + 基地址 helper。
struct S5de {
    char head[0x404];
    int off;
    char* base();
    char* get();
};
