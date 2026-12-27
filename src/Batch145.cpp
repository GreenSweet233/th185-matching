#include "Batch145.hpp"

namespace {
struct Inner145 {
    char unknown_0[0xc];
    void* ptr;
};
struct Outer145 {
    char unknown_0[0x5590];
    Inner145* inner;
};
}  // namespace

// ===========================================================================
// 0x004400B0（14 字节，/O2 /GS- /Oy-）
// 从 +0x5590 取内部对象，再转发其 +0xc 指针到 0x48F1C0（尾调用）。
// ===========================================================================
//@witness func=0x004400B0 kind=fastcall
extern "C" void __fastcall forward_145(Outer145* outer) {
    Inner145* in = outer->inner;
    sub_48f1c0_145(in->ptr);
}

// ===========================================================================
// 0x0049EE23（98 字节，/O1 /hotpatch /arch:IA32）
// 按 mode 切换 locale 对象 +0x350 的 bit1；-1 置全局标志，0 仅查询，其余报错 0x16。
// ===========================================================================
//@witness func=0x0049EE23 kind=cdecl
int __cdecl set_locale_mode_145(int mode) {
    char* loc = (char*)get_49fad9_145();
    int cur = (*(int*)(loc + 0x350) & 2) ? 1 : 2;
    int flags = *(int*)(loc + 0x350);
    switch (mode) {
    case -1:
        g_4c9330_145 |= -1;
        break;
    case 0:
        break;
    case 1:
        flags |= 2;
        *(int*)(loc + 0x350) = flags;
        break;
    case 2:
        flags &= ~2;
        *(int*)(loc + 0x350) = flags;
        break;
    default:
        *err_49f104_145() = 0x16;
        err_49d79d_145();
        return -1;
    }
    return cur;
}
