#include "Batch85.hpp"

// ===========================================================================
// 32 位随机数（0x00402800，139 字节，/O2）
// ===========================================================================
//@witness func=0x00402800 kind=thiscall
unsigned int Rng::rand_u32() {
    if (g_CriticalSections85.enabled) {
        EnterCriticalSection(&g_CriticalSections85.cs[10]);
        g_CriticalSections85.depth[10]++;
    }
    generation_count++;
    unsigned short a = (seed ^ 0x9630) - 0x6553;
    seed = (((a & 0xc000) >> 14) + (unsigned int)a * 4) & 0xffff;
    generation_count++;
    unsigned short b = (seed ^ 0x9630) - 0x6553;
    seed = (((b & 0xc000) >> 14) + (unsigned int)b * 4) & 0xffff;
    if (g_CriticalSections85.enabled) {
        LeaveCriticalSection(&g_CriticalSections85.cs[10]);
        g_CriticalSections85.depth[10]--;
    }
    return ((unsigned int)a << 16) | b;
}
