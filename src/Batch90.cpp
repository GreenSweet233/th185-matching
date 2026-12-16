#include "Batch90.hpp"

namespace {
struct Section90 {
    int unknown[6];
};
struct CriticalSections90 {
    Section90 cs[14];
    unsigned char depth[14];
    bool enabled;
};
struct ThreadInf90 {
    char unknown_0[4];
    void* handle;
    unsigned int id;
    int stop_requested;
    int should_run;
    int unk_14;
    void* start;
};
}

extern "C" CriticalSections90 g_CriticalSections90;
extern "C" ThreadInf90 g_sup_thread;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(Section90* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(Section90* section);
extern "C" void __fastcall join_if_running_402c30(ThreadInf90* self);
extern "C" void* __cdecl beginthreadex_4947f2(void* security, unsigned stack_size, void* start, void* arg, unsigned flags, unsigned int* thread_id);

// ===========================================================================
// 启动 Supervisor 线程（0x0045AF80，126 字节，/O2）
// ===========================================================================
//@witness func=0x0045AF80 kind=free
int __stdcall start_thread_45af80(void* start, void* arg) {
    if (g_CriticalSections90.enabled) {
        EnterCriticalSection(&g_CriticalSections90.cs[6]);
        g_CriticalSections90.depth[6]++;
    }
    join_if_running_402c30(&g_sup_thread);
    g_sup_thread.start = start;
    g_sup_thread.should_run = 1;
    g_sup_thread.stop_requested = 0;
    g_sup_thread.handle = beginthreadex_4947f2(0, 0, start, 0, 0, &g_sup_thread.id);
    if (g_CriticalSections90.enabled) {
        LeaveCriticalSection(&g_CriticalSections90.cs[6]);
        g_CriticalSections90.depth[6]--;
    }
    return 0;
}
