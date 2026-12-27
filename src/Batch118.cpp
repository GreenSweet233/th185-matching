#include "Batch118.hpp"

// ---------------------------------------------------------------------------
// 1. 四个全局整体赋值（0x004A3CE2，30 字节，/O2 /hotpatch /arch:IA32）
// ---------------------------------------------------------------------------
//@witness func=0x004A3CE2 kind=cdecl
void set_four_globals118(int v) {
    *reinterpret_cast<int*>(0x004D7A6Cu) = v;
    *reinterpret_cast<int*>(0x004D7A70u) = v;
    *reinterpret_cast<int*>(0x004D7A74u) = v;
    *reinterpret_cast<int*>(0x004D7A78u) = v;
}

// ---------------------------------------------------------------------------
// 2. 指针校验 + 取全局到 *out（0x004A1744 / 0x004A1770 / 0x004A179C，各 44B）
//    /O1 /hotpatch /arch:IA32；空指针走 errno 0x16 错误路径，成功返回 0。
// ---------------------------------------------------------------------------
extern "C" int* __cdecl err_slot_49f104();
extern "C" void __cdecl notify_zero_49d79d();
extern "C" int g_4d7818;
extern "C" int g_4d781c;
extern "C" int g_4d7814;

//@witness func=0x004A1744 kind=cdecl
int get_4d7818_118(int* out) {
    if (out == 0) {
        *err_slot_49f104() = 0x16;
        notify_zero_49d79d();
        return 0x16;
    }
    *out = g_4d7818;
    return 0;
}

//@witness func=0x004A1770 kind=cdecl
int get_4d781c_118(int* out) {
    if (out == 0) {
        *err_slot_49f104() = 0x16;
        notify_zero_49d79d();
        return 0x16;
    }
    *out = g_4d781c;
    return 0;
}

//@witness func=0x004A179C kind=cdecl
int get_4d7814_118(int* out) {
    if (out == 0) {
        *err_slot_49f104() = 0x16;
        notify_zero_49d79d();
        return 0x16;
    }
    *out = g_4d7814;
    return 0;
}

// ---------------------------------------------------------------------------
// 3. 有界字符串长度（0x004A91CF，28 字节，/O1 /hotpatch /arch:IA32）
//    do { if (i==max) break; ++i; } while (s[i]!=0); 才会生成 jump-over-loop。
// ---------------------------------------------------------------------------
//@witness func=0x004A91CF kind=cdecl
int bounded_len118(const char* s, int max) {
    int i = 0;
    if (*s != 0) {
        do {
            if (i == max) {
                break;
            }
            ++i;
        } while (s[i] != 0);
    }
    return i;
}
