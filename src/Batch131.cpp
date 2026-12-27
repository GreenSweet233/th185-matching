#include "Batch131.hpp"

// ===========================================================================
// 0x004A8D69（75 字节，/O1 /hotpatch /arch:IA32）
// 用两个输入的 int 调 helper，再让 0x4A8D4C 产生两个 int 结果并校验相等；
// 不等或 helper 失败返回 1，相等返回 0。
// ===========================================================================
//@witness func=0x004A8D69 kind=cdecl
int __cdecl check_pair_131(int* p) {
    sub_4a7353_131(p[0]);
    sub_4a73bb_131(p[1]);
    int out[2] = {0, 0};
    if (sub_4a8d4c_131(out) != 0) {
        return 1;
    }
    if (p[0] != out[0] || p[1] != out[1]) {
        return 1;
    }
    return 0;
}

// ===========================================================================
// 0x004A8DB4（77 字节，/O1 /hotpatch /arch:IA32）
// 取两个 int 结果写入 out；把第一个 | 0x1F 后交给 0x4A8D69 校验；
// 任一步失败返回 1，否则调 0x4A4D0D 并返回 0。
// ===========================================================================
//@witness func=0x004A8DB4 kind=cdecl
int __cdecl make_and_check_131(int* out) {
    int tmp[2] = {0, 0};
    if (sub_4a8d4c_131(tmp) != 0) {
        return 1;
    }
    out[0] = tmp[0];
    out[1] = tmp[1];
    tmp[0] |= 0x1f;
    if (sub_4a8d69_131(tmp) != 0) {
        return 1;
    }
    sub_4a4d0d_131();
    return 0;
}
