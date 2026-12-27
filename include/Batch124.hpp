#pragma once

// Batch124：38 个新匹配函数（wrapper / U26 族 / hotpatch 族 / CFG 回调 / 位图辅助）。

#include <intrin.h>

// ---- 外部 helper（已匹配或尚未匹配；P1 屏蔽调用重定位，只需签名正确） ----
extern "C" int* __cdecl err_slot_124();
extern "C" void __cdecl notify_zero_124();
extern "C" int __cdecl errno_map_124(unsigned long);
extern "C" int __cdecl encode_value_124(unsigned);
extern "C" int __cdecl sub3_124(int, int, int);
extern "C" void __cdecl sub2_124(void*, unsigned);
extern "C" void __cdecl release_obj_124(void*);
extern "C" int __cdecl sub4_124(int, int, int, int);
extern "C" int __cdecl sub5_124(int, int, int, int, int);
extern "C" int __cdecl sub6_124(int, int, int, int, int, int, int);
extern "C" int __cdecl sub7_124(int, int, int, int, int, int, int);
extern "C" int __cdecl sub_out_124(int, int, char*, int);
extern "C" int __cdecl cb_54_124(void*, int);
extern "C" unsigned short __cdecl cb_83_124(void*, int);
extern "C" bool __cdecl pred_bit_124(unsigned);
extern "C" int __cdecl sub_4a137c_124(int, int);
extern "C" int __cdecl lookup_key_124(void*);
extern "C" void __cdecl sub_a417d_124();
extern "C" bool __cdecl sub_4a3bbc_124(const void*, const void*);
extern "C" __declspec(dllimport) int __stdcall HeapFree(void*, unsigned long, void*);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall imp4_124(void*, void*, void*, void*);

// ---- 全局符号（P1 屏蔽绝对地址重定位） ----
extern unsigned g_4c8a4c_124;
extern void* g_4d7a68_124;
extern int g_4d751c_124;
extern int g_4d7504_124;

// ---- 结构体 ----

// 0x0049382D：释放并清空 +0x404 处指针。
struct Slot404124 {
    char unknown_00[0x404];
    void* p;
    void clear();
};

// 0x00493847 / 0x00498F00：移动赋值（清空源）。
struct MoveAssign124 {
    void* p;
    MoveAssign124& take(MoveAssign124& other);
};

// 0x00495EE0 / 0x00495EFA：带标志位的单指针清理。
struct ClearSlot124 {
    char unknown_00[8];
    void* p;             // +0x08
    char unknown_0c[8];
    unsigned char flag;  // +0x14
    void clear();
};

// 0x0049C199 / 0x0049C1B6 / 0x0049CF61 使用的环形状态。
struct Ring124 {
    int start;   // +0x00
    int end;     // +0x04
    int index;   // +0x08
    int step_back(int mode);
    int insert(unsigned short w);
    void back(unsigned short w);
};

struct RingOwner124A {
    char unknown_00[8];
    Ring124 ring;        // +0x08
    char unknown_14[0x54];
    int f68;             // +0x68
    bool go();
};

struct RingOwner124B {
    char unknown_00[8];
    Ring124 ring;        // +0x08
    char unknown_14[0x3c];
    int f50;             // +0x50
    bool go();
};

// 0x0049E5D8 / 0x0049E601：单槽回调清理对象。
struct CallbackSlot124 {
    void* slot;
    void run(void (__cdecl *cb)(void*));
};
