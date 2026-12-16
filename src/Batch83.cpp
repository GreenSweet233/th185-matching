#include "Batch83.hpp"

#include <windows.h>

namespace {
struct Section {
    int unknown[6];
};
struct CriticalSections {
    Section cs[14];
    unsigned char depth[14];
    bool enabled;
};
}

extern "C" CriticalSections g_CriticalSections;

// ===========================================================================
// 文件存在性检查（0x00402270，128 字节，/O2）
// ===========================================================================
//@witness func=0x00402270 kind=free
BOOL __fastcall file_exists_402270(const char* path) {
    if (g_CriticalSections.enabled) {
        EnterCriticalSection((CRITICAL_SECTION*)&g_CriticalSections.cs[2]);
        g_CriticalSections.depth[2]++;
    }
    HANDLE h = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                           FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN, NULL);
    if (h != INVALID_HANDLE_VALUE) {
        CloseHandle(h);
        if (g_CriticalSections.enabled) {
            LeaveCriticalSection((CRITICAL_SECTION*)&g_CriticalSections.cs[2]);
            g_CriticalSections.depth[2]--;
        }
        return TRUE;
    }
    if (g_CriticalSections.enabled) {
        LeaveCriticalSection((CRITICAL_SECTION*)&g_CriticalSections.cs[2]);
        g_CriticalSections.depth[2]--;
    }
    return FALSE;
}
