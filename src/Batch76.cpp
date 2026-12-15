#include "Batch76.hpp"

// ===========================================================================
// 线程创建包装（0x00492677，75 字节，/O1）
// ===========================================================================
//@witness func=0x00492677 kind=free
void* start_492677(void* arg) {
    void* h = g_4af124(arg, 0, kThreadStackSize);
    if (h) return h;
    if (g_4af098() != kErrorAlreadyExists) return 0;
    if (helper_49efc9(arg, &g_4b03e4, kThreadTableCount) == 0) return 0;
    return g_4af124(arg, 0, 0);
}
