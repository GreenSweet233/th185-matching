#include "Batch72.hpp"

// ===========================================================================
// 全局数组清理循环（0x00492438，47 字节，/O1）
// ===========================================================================
//@witness func=0x00492438 kind=free
bool clear_entries() {
    int count = g_count_4d7350;
    if (!count) return true;
    int offset = count * kEntrySize;
    while (count) {
        g_release_4af0dc(g_entries_4d7320 + offset);
        --g_count_4d7350;
        offset -= kEntrySize;
        --count;
    }
    return true;
}
