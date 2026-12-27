#pragma once

// Batch143：2 个新匹配函数（回调释放 / 指针数组释放）。

struct Item143 {
    char unknown_0[8];
    int* f8;
    int* fc;
};

struct Holder143 {
    Item143* ptr;
    void clear();
};

extern void (__stdcall* g_cb_4af08c_143)(void*);
extern void (__stdcall* g_cb_4af128_143)(void*);
extern "C" void __cdecl free_49f051_143(void*);
extern "C" int* __fastcall get_499242_143(void*);
extern "C" int* __fastcall get_499267_143(void*);
