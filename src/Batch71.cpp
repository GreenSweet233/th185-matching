#include "Batch71.hpp"

// ===========================================================================
// 第 71 批：线程数组初始化循环（0x004923FC，60 字节，/O1）
// ===========================================================================
//@witness func=0x004923FC kind=free
bool init_4923fc() {
    char* entry = g_entries_4d7338;
    for (unsigned offset = 0; offset < kEntryStride; offset += kEntryStride, entry += kEntryStride) {
        if (helper_4927b1(entry, kWorkerStackSize, 0) == 0) {
            helper_492438();
            return false;
        }
        ++g_count_4d7350;
    }
    return true;
}
