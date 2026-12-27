#include "Batch135.hpp"

// ===========================================================================
// 0x0049CEF7（75 字节，/O1 /hotpatch /arch:IA32）
// 成员：64 位 cur 先自减；仅当 start==0 或 cur<=start 时，若 ch 非 0 且非 0xFFFF
// 则调用 ring->back(ch)（thiscall，ret 4）。
// ===========================================================================
//@witness func=0x0049CEF7 kind=thiscall
void C135::step(unsigned short ch) {
    --cur;
    if (start == 0 || cur <= start) {
        if (ch != 0 && ch != 0xffff) ring->back(ch);
    }
}

// ===========================================================================
// 0x0049FA8E（75 字节，/O1 /hotpatch /arch:IA32）
// 给 +0x4C 的引用计数指针槽赋新值：旧值非空时先 0x4A4B14 减引用，
// 若归零且非哨兵 0x4C8B48 再 0x4A4949 释放；随后写入新值，非空则 0x4A48CC 加引用。
// ===========================================================================
//@witness func=0x0049FA8E kind=cdecl
void __cdecl assign_135(void* raw, int val) {
    int* slot = (int*)((char*)raw + 0x4c);
    if (*slot) {
        sub_4a4b14_135(*slot);
        int old = *slot;
        if (old != g_4d752c && old != 0x4c8b48 && *(int*)(old + 0xc) == 0) {
            sub_4a4949_135(old);
        }
    }
    *slot = val;
    if (val) sub_4a48cc_135(val);
}
