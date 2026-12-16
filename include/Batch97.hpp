#pragma once

/**
 * 第 97 批：两个单回调 Manager 删除析构（0x441690、0x4777B0）。
 * 内联一次 unregister_locked，清全局，再按目标大小删除 this。
 */

struct Section97 {
    int unknown[6];
};

struct CriticalSections97 {
    Section97 cs[14];
    unsigned char depth[14];
    bool enabled;
};

extern "C" CriticalSections97 g_CriticalSections97;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(Section97* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(Section97* section);

struct UpdateFunc97;

struct UpdateFuncRegistry97 {
    void unregister_locked(UpdateFunc97* f) {
        if (f != 0) {
            if (g_CriticalSections97.enabled) {
                EnterCriticalSection(&g_CriticalSections97.cs[0]);
                g_CriticalSections97.depth[0]++;
            }
            unregister(f);
            if (g_CriticalSections97.enabled) {
                LeaveCriticalSection(&g_CriticalSections97.cs[0]);
                g_CriticalSections97.depth[0]--;
            }
        }
    }
    void unregister(UpdateFunc97* f);
};

struct Holder97 {
    char unknown_0[4];
    UpdateFunc97* at4;
    UpdateFunc97* at8;
    Holder97* destroy_38(int flags);
    Holder97* destroy_10(int flags);
};

extern "C" UpdateFuncRegistry97* g_UpdateFuncRegistry97;
extern "C" int g_holder_global97;
extern "C" void __cdecl operator_delete_48f711(void* pointer, unsigned int size);
