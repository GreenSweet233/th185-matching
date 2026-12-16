#include "Batch87.hpp"

namespace {
struct SoundManager87 {
    void* init_thread;
    void* load_thread;
    char unknown_0[4];
    int thread_state;
};
}

extern "C" SoundManager87 g_SoundManager;
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

// ===========================================================================
// 停止 sound 线程（0x00478750，170 字节，/O2）
// ===========================================================================
//@witness func=0x00478750 kind=free
int stop_threads_478750() {
    if (g_SoundManager.init_thread == 0) return 0;
    if (g_SoundManager.thread_state == 0) g_SoundManager.thread_state = 1;
    for (;;) {
        if (WaitForSingleObject(g_SoundManager.init_thread, 100) != 0x102) break;
        Sleep(1);
    }
    for (;;) {
        if (WaitForSingleObject(g_SoundManager.load_thread, 100) != 0x102) break;
        Sleep(1);
    }
    CloseHandle(g_SoundManager.init_thread);
    CloseHandle(g_SoundManager.load_thread);
    g_SoundManager.init_thread = 0;
    g_SoundManager.load_thread = 0;
    return 0;
}
