#include "Batch119.hpp"

// ---------------------------------------------------------------------------
// 1. 环形/区间游标后退（0x0049CF42，31 字节，/O2 /hotpatch /arch:IA32）
//    v=index；v==start 不动；v==end && mode==-1 也不动；否则 v-- 并回写。
// ---------------------------------------------------------------------------
//@witness func=0x0049CF42 kind=thiscall
int RingState119::step_back(int mode) {
    int v = index;
    if (v == start) {
        return v;
    }
    if (v != end || mode != -1) {
        --v;
        index = v;
    }
    return v;
}

// ---------------------------------------------------------------------------
// 2. 键值对相等比较（0x0049C21B / 0x0049C240，各 37 字节，/O1 /hotpatch /arch:IA32）
//    失败时写 *flag=0；必须写成 `if (x != key_a || y != key_b) { *flag=0; return false; }`
//    才生成目标 jmp-over-else 的单出口布局。
// ---------------------------------------------------------------------------
//@witness func=0x0049C21B+0x0049C240 kind=thiscall
bool PairEntry119::equals(int x, int y) {
    if (x != key_a || y != key_b) {
        *flag = 0;
        return false;
    }
    return true;
}
