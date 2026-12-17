#pragma once

/**
 * 第 104 批：0x00461260，Manager104::destroy_big（251B，/O2）。
 * 与 Batch96 的 Manager 删除析构同型（两次 unregister_locked、清全局、delete this），
 * 额外在清全局后对全局对象 0x529e88 的一个字段调用释放方法 0x48a700、
 * 释放 +0x48240 的堆缓冲（free 0x49337f）、析构 +0x14 的子对象（0x4243e0），
 * 最后按大小 0x482e4 调用 operator delete 0x48f711。
 */

struct Section104 { int unknown[6]; };
struct CriticalSections104 { Section104 cs[14]; unsigned char depth[14]; bool enabled; };
extern "C" CriticalSections104 g_CriticalSections104;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(Section104* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(Section104* section);
struct UpdateFunc104;
struct UpdateFuncRegistry104 {
    void unregister_locked(UpdateFunc104* f) {
        if (f != 0) {
            if (g_CriticalSections104.enabled) { EnterCriticalSection(&g_CriticalSections104.cs[0]); g_CriticalSections104.depth[0]++; }
            unregister(f);
            if (g_CriticalSections104.enabled) { LeaveCriticalSection(&g_CriticalSections104.cs[0]); g_CriticalSections104.depth[0]--; }
        }
    }
    void unregister(UpdateFunc104* f);
};

struct Manager104 {
    char unknown_0[4];
    UpdateFunc104* on_tick;
    UpdateFunc104* on_draw;
    char unknown_1[0x14 - 0xc];
    char subobj_14[0x10];
    char unknown_2[0x48240 - 0x24];
    void* ptr_48240;
    char unknown_3[0x10];
    Manager104* destroy_big(int flags);
};

extern "C" UpdateFuncRegistry104* g_UpdateFuncRegistry104;
extern "C" int g_manager_global104;
extern "C" void __cdecl operator_delete_48f711(void* pointer, unsigned int size);
extern "C" void __cdecl free_49337f(void* p);
extern "C" void __fastcall sub_destroy_4243e0(void* p);
struct D3dPtr104 { char unknown[0x3120750]; void* field; void release_field(void* arg); };
extern "C" D3dPtr104* g_d3dptr_529e88;