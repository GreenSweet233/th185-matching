#pragma once

/**
 * 第 96 批：6 个 Manager 析构 / 删除目标（0x44CE20、0x45D350、0x469A20、
 * 0x459220、0x4218E0、0x470B80）。它们都内联两次 unregister_locked，
 * 清理对应全局 Manager 指针，再按目标大小释放 this。
 */

struct Section96 {
    int unknown[6];
};

struct CriticalSections96 {
    Section96 cs[14];
    unsigned char depth[14];
    bool enabled;
};

extern "C" CriticalSections96 g_CriticalSections96;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(Section96* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(Section96* section);

struct UpdateFunc96;

struct UpdateFuncRegistry96 {
    void unregister_locked(UpdateFunc96* f) {
        if (f != 0) {
            if (g_CriticalSections96.enabled) {
                EnterCriticalSection(&g_CriticalSections96.cs[0]);
                g_CriticalSections96.depth[0]++;
            }
            unregister(f);
            if (g_CriticalSections96.enabled) {
                LeaveCriticalSection(&g_CriticalSections96.cs[0]);
                g_CriticalSections96.depth[0]--;
            }
        }
    }
    void unregister(UpdateFunc96* f);
};

struct Manager96 {
    char unknown_0[4];
    UpdateFunc96* on_tick;
    UpdateFunc96* on_draw;
    Manager96* destroy_popup_180(int flags);
    Manager96* destroy_popup_138(int flags);
    Manager96* destroy_subobject_1044(int flags);
    Manager96* destroy_popup_74(int flags);
    Manager96* destroy_popup_248(int flags);
    Manager96* destroy_popup_244(int flags);
};

extern "C" UpdateFuncRegistry96* g_UpdateFuncRegistry96;
extern "C" int g_manager_global96;
extern "C" void __cdecl common_45c930();
extern "C" void __fastcall subobject_destroy_96(void* subobject);
extern "C" void __cdecl operator_delete_48f711(void* pointer, unsigned int size);
