#pragma once

/**
 * 第 52 批：1 个两段转发包装（| 地址 | 长度 | 形态 | flags | 逐字节 MATCH）。
 *
 * | 地址 | 长度 | 形态 | flags |
 * |---|---:|---|---|
 * | `0x0045C9F0` | 37 | __cdecl：helperA(a1,-1,a2,0,&a3) 返回结构指针，取前两字段传给 helperB | /O2 |
 *
 * 目标序列：
 *   lea eax,[ebp+0x10]; push eax; push 0; push [ebp+0xc]; push -1; push [ebp+8];
 *   call 0x45c9e0; push [eax+4]; push [eax]; call 0x49d214; add esp,0x1c; pop ebp; ret
 *
 * 两个 helper 都是 cdecl（所以末尾需要 add esp,0x1c 一次清掉 5+2 个参数）。
 * helperA 返回 `WrapperResult52*`，helperB 用 void 才能让调用方保留 add esp。
 * 前 5 个参数的顺序从 push 顺序反推：先 push 最后一参，最终形参为 (a1,-1,a2,0,&a3)。
 */

struct WrapperResult52 {
    int f0;
    int f4;
};

extern WrapperResult52* __cdecl helperA_45c9e0(int first, int second, int third, int fourth, void* fifth);
extern void __cdecl helperB_49d214(int first, int second);

struct CallForwardProbe52 {
    static void __cdecl run(int first, int second, int third);
};
