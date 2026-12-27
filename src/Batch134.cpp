#include "Batch134.hpp"

// ===========================================================================
// 0x004978F3（58 字节，/O1 /hotpatch /arch:IA32）
// 4 字节表 0x4B14A8/0x4B14AC：逐字节若命中任一国两表之一则调用 0x49BA58
// 并把返回值写回同一位置；任一字节都不命中立即失败，全部完成返回 true。
// ===========================================================================
//@witness func=0x004978F3 kind=cdecl
bool __cdecl map_bytes4_134(unsigned char* p, void* timer) {
    bool ok = false;
    int i = 0;
    for (;;) {
        unsigned char c = *p;
        if (c != g_4b14a8[i] && c != g_4b14ac[i]) break;
        *p = sub_49ba58_134(timer);
        ++i;
        if (i == 4) {
            ok = true;
            break;
        }
    }
    return ok;
}

// ===========================================================================
// 0x0049796D（58 字节，/O1 /hotpatch /arch:IA32）
// 同型：5 字节表 0x4B1498/0x4B14A0。
// ===========================================================================
//@witness func=0x0049796D kind=cdecl
bool __cdecl map_bytes5_134(unsigned char* p, void* timer) {
    bool ok = false;
    int i = 0;
    for (;;) {
        unsigned char c = *p;
        if (c != g_4b1498[i] && c != g_4b14a0[i]) break;
        *p = sub_49ba58_134(timer);
        ++i;
        if (i == 5) {
            ok = true;
            break;
        }
    }
    return ok;
}

// ===========================================================================
// 0x0049792D（64 字节，/O1 /hotpatch /arch:IA32）
// 4 个宽字符表 0x4B1488/0x4B1490，调用 0x49BA8F 返回新字并写回。
// ===========================================================================
//@witness func=0x0049792D kind=cdecl
bool __cdecl map_words4_134(unsigned short* p, void* timer) {
    bool ok = false;
    int i = 0;
    for (;;) {
        unsigned short c = *p;
        if (c != g_4b1488[i] && c != g_4b1490[i]) break;
        *p = sub_49ba8f_134(timer);
        ++i;
        if (i == 4) {
            ok = true;
            break;
        }
    }
    return ok;
}

// ===========================================================================
// 0x004979A7（64 字节，/O1 /hotpatch /arch:IA32）
// 同型：5 个宽字符表 0x4B1470/0x4B147C。
// ===========================================================================
//@witness func=0x004979A7 kind=cdecl
bool __cdecl map_words5_134(unsigned short* p, void* timer) {
    bool ok = false;
    int i = 0;
    for (;;) {
        unsigned short c = *p;
        if (c != g_4b1470[i] && c != g_4b147c[i]) break;
        *p = sub_49ba8f_134(timer);
        ++i;
        if (i == 5) {
            ok = true;
            break;
        }
    }
    return ok;
}
