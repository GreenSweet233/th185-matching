#include "Batch139.hpp"

// ===========================================================================
// 0x004A83FF（113 字节，/O1 /hotpatch /arch:IA32）
// 索引合法（0x4A6BBE 非 0）且块 +0x28 高位置位时，若线程 locale +0xA8 为 0
// 还需块 +0x29 非 0；最后把块 +0x18 指针送入 0x4AF18C(&out) 并返回结果非 0。
// ===========================================================================
//@witness func=0x004A83FF kind=cdecl
bool __cdecl check_loc_139(int idx) {
    if (!sub_4a6bbe_139(idx)) return false;
    int hi = idx >> 6;
    int off = (idx & 0x3f) * 0x38;
    unsigned char* p = (unsigned char*)g_4d7530[hi];
    if ((signed char)p[off + 0x28] >= 0) return false;
    int* loc = *(int**)((char*)sub_49fad9_139() + 0x4c);
    if (*(int*)((char*)loc + 0xa8) == 0) {
        if (((unsigned char*)g_4d7530[hi])[off + 0x29] == 0) return false;
    }
    int out;
    if (imp_4af18c_139(*(void**)((char*)g_4d7530[hi] + off + 0x18), &out) == 0) return false;
    return true;
}
