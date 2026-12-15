#include "Batch74.hpp"

// ===========================================================================
// 静态初始化保护（0x004A3275，72 字节，/O2）
// ===========================================================================
//@witness func=0x004A3275 kind=free
bool init_4a3275() {
    if (g_4d7a4c) return true;
    g_4d7a44 = (int*)&g_4c8db8;
    g_4d7a40 = (int*)&g_4c90e0;
    g_4d7a3c = (int*)&g_4c8fd8;
    int h = helper_49fb96();
    helper_4a30c1(kInitState, 1, h, &g_4d7a44);
    g_4d7a4c = true;
    return true;
}
