#pragma once

/**
 * 第 55 批：1 个 64 位标志 OR 包装（| 地址 | 长度 | 形态 | flags | 逐字节 MATCH）。
 *
 * | 地址 | 长度 | 形态 | flags |
 * |---|---:|---|---|
 * | `0x00490598` | 29 | 调 helper1 返回 Q64 指针后 v |= 0x24，再调 helper2 后 v |= 2 | /O2 |
 *
 * 目标序列：call 0x404bd0; mov ecx,[eax+4]; or dword [eax],0x24; mov [eax+4],ecx;
 *   call 0x45c9e0; mov ecx,[eax+4]; or dword [eax],2; mov [eax+4],ecx; ret
 * 关键：必须写成 unsigned long long 的 v |= 常量（64 位 RMW）；
 * 写成 unsigned:32 位域只会得到 17 字节的 or dword [eax], imm（不会保留高 32 位）。
 */

struct Q64Flag55 {
    unsigned long long v;
};

extern Q64Flag55* __cdecl h1_404bd0();
extern Q64Flag55* __cdecl h2_45c9e0();

struct FlagOrProbe55 {
    static void __cdecl run();
};
