#pragma once

/**
 * 第 86 批：注销 UpdateFunc 回调的方法（0x00478690，176B，/O2）。
 * 目标内联了 unregister_locked 的 CS_UPDATE_FUNC_REGISTRY 保护。
 */

struct Section86 {
    int unknown[6];
};
struct CriticalSections86 {
    Section86 cs[14];
    unsigned char depth[14];
    bool enabled;
};

extern "C" CriticalSections86 g_CriticalSections86;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(Section86* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(Section86* section);

struct UpdateFunc86;

struct UpdateFuncRegistry86 {
    void unregister_locked(UpdateFunc86* f) {
        if (f != 0) {
            if (g_CriticalSections86.enabled) {
                EnterCriticalSection(&g_CriticalSections86.cs[0]);
                g_CriticalSections86.depth[0]++;
            }
            unregister(f);
            if (g_CriticalSections86.enabled) {
                LeaveCriticalSection(&g_CriticalSections86.cs[0]);
                g_CriticalSections86.depth[0]--;
            }
        }
    }
    void unregister(UpdateFunc86* f);
};

extern "C" UpdateFuncRegistry86* g_UpdateFuncRegistry86;

struct Owner86 {
    char unknown_0[4];
    UpdateFunc86* on_tick;
    UpdateFunc86* on_draw;
    void cleanup();
};
