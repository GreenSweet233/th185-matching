#pragma once

// Batch130：5 个新匹配函数（两个 switch 成员分派 + 三个 CFG 9 参/3 参回调包装）。

// ---- 外部 helper ----
extern "C" int __cdecl sub_4a0d8e_130(int, void*, void*, void*);
extern "C" __declspec(dllimport) int __stdcall imp_4af1b4_130(int, int);
extern "C" void* __cdecl get_4a0c79_130();
extern "C" void* __cdecl get_4a0c93_130();
extern "C" int __stdcall sub_4a10b4_130(int, int, int, int, int, int, int);
extern "C" __declspec(dllimport) int __stdcall imp_4af0f0_130(int);
extern "C" __declspec(dllimport) int __stdcall imp_4af0ec_130(int);

// ---- 结构体 ----

// 0x0049C109 / 0x0049C151 使用的 +0x18 子对象与宿主。
struct Sub130 {
    int evalA();
    int evalB();
};

struct Switch130 {
    char unknown_00[0x18];
    Sub130 sub;              // +0x18
    bool preA();
    bool preB();
    bool ha1(int a, int b);
    bool ha2(int a, int b);
    bool hb1(int a, int b);
    bool hb2(int a, int b);
    bool stepA(int mode);
    bool stepB(int mode);
};
