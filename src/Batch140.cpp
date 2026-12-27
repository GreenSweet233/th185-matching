#include "Batch140.hpp"

namespace {
struct Guard140 {
    void* owner;
    void* loc;
    int f8;
    unsigned char flag;
    char tail[3];
    Guard140* init(void* arg);
    ~Guard140() {
        if (flag) *(int*)((char*)owner + 0x350) &= ~2;
    }
};
}  // namespace

// ===========================================================================
// 0x004A2E6B（113 字节，/O1 /hotpatch /arch:IA32）
// 局部 Guard 以 0 初始化并清 g_4D7A48；按 code 分支：-2/-3 置位后调导入，
// -4 置位后返回 locale+8，其它原样返回；Guard 内联析构还原 owner+0x350 bit1。
// ===========================================================================
//@witness func=0x004A2E6B kind=cdecl
int __cdecl guard_code_140(int code) {
    Guard140 guard;
    guard.init(0);
    g_4d7a48 = 0;
    if (code == -2) {
        g_4d7a48 = 1;
        return imp_4af05c_140();
    }
    if (code == -3) {
        g_4d7a48 = 1;
        return imp_4af060_140();
    }
    if (code == -4) {
        g_4d7a48 = 1;
        return *(int*)((char*)guard.loc + 8);
    }
    return code;
}

// ===========================================================================
// 0x004A518A（58 字节，/O1 /hotpatch /arch:IA32）
// Guard 以 b 初始化后调 0x494650(*(void**)guard.loc, a, 0x8000)，返回值经
// Guard 内联析构保留在 eax 中返回。
// ===========================================================================
//@witness func=0x004A518A kind=cdecl
int __cdecl guard_call_140(int a, void* b) {
    Guard140 guard;
    guard.init(b);
    return sub_494650_140(*(void**)guard.loc, a, 0x8000);
}

// ===========================================================================
// 0x004A6E93（73 字节，/O1 /hotpatch /arch:IA32）
// Guard 以 b 初始化后调 0x4A6CA9(&guard.loc, a1..a8)（9 参 cdecl），
// 返回值经内联析构保留在 eax 返回。
// ===========================================================================
//@witness func=0x004A6E93 kind=cdecl
int __cdecl guard_call9_140(void* b, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8) {
    Guard140 guard;
    guard.init(b);
    return sub_4a6ca9_140(&guard.loc, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
}
