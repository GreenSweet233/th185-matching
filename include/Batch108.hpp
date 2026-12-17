#pragma once
/**
 * 第 108 批：0x00472430，S2430::cleanup（128 字节，/O2）。
 * 若 this+0x114 非空：通过三个全局函数指针（0x4af034/0x4af030/0x4af038）
 * 依次调用，然后把若干字段复位并返回 true；否则返回 false。
 * 三个全局指针均为 __stdcall（无 add esp 收尾），与原版三次间接调用一致。
 */

extern "C" int (__stdcall *g_fn34)(int, int);
extern "C" int (__stdcall *g_fn30)(void*);
extern "C" int (__stdcall *g_fn38)(void*);

struct S2430 {
    char unknown[0x100];
    int f100;
    int f104;
    int f108;
    char unknown2[0x114 - 0x10c];
    void* f114;
    void* f118;
    void* f11c;
    int f120;
    bool cleanup();
};