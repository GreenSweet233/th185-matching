#pragma once

/**
 * 第 85 批：RNG 32 位随机数生成（0x00402800，139B，/O2）。
 * 使用 g_CriticalSections85.cs[10]；种子在 seed，步数在 generation_count。
 */

struct Section85 {
    int unknown[6];
};
struct CriticalSections85 {
    Section85 cs[14];
    unsigned char depth[14];
    bool enabled;
};

extern "C" CriticalSections85 g_CriticalSections85;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(Section85* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(Section85* section);

struct Rng {
    unsigned short seed;
    unsigned int generation_count;
    unsigned int rand_u32();
};
