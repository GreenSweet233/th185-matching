#pragma once

/**
 * 第 98 批：0x0045E320，带 25 个子对象清理循环的 Manager 删除析构（247B）。
 * 两次 unregister_locked 后逐项析构/释放 items[25]，清全局，再按 0x400 删除 this。
 */

struct Section98 {
    int unknown[6];
};

struct CriticalSections98 {
    Section98 cs[14];
    unsigned char depth[14];
    bool enabled;
};

extern "C" CriticalSections98 g_CriticalSections98;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(Section98* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(Section98* section);

struct UpdateFunc98;

struct UpdateFuncRegistry98 {
    void unregister_locked(UpdateFunc98* f) {
        if (f != 0) {
            if (g_CriticalSections98.enabled) {
                EnterCriticalSection(&g_CriticalSections98.cs[0]);
                g_CriticalSections98.depth[0]++;
            }
            unregister(f);
            if (g_CriticalSections98.enabled) {
                LeaveCriticalSection(&g_CriticalSections98.cs[0]);
                g_CriticalSections98.depth[0]--;
            }
        }
    }
    void unregister(UpdateFunc98* f);
};

struct Child98;

struct Holder98 {
    char unknown_0[4];
    UpdateFunc98* cb4;
    UpdateFunc98* cb8;
    char unknown_1[0x214 - 0xc];
    Child98* items[25];
    Holder98* destroy_big(int flags);
};

extern "C" UpdateFuncRegistry98* g_UpdateFuncRegistry98;
extern "C" int g_holder_global98;
extern "C" void __fastcall destroy_child_467550(Child98* child);
extern "C" void __cdecl operator_delete_48f711(void* pointer, unsigned int size);
