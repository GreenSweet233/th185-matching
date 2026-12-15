#include "Batch47.hpp"

// ===========================================================================
// 1. int 数组查值（0x00423FC0，61 字节）
// ===========================================================================
//
// ```asm
// 558bec 56              push ebp / mov ebp,esp / push esi
// 8bb1 d4000000          mov esi,[ecx+0xd4]      ; count
// 33d2 85f6 7e1c         xor edx,edx / test esi,esi / jle ret0
// 8d81 90000000          lea eax,[ecx+0x90]      ; items
// 8b4d08                 mov ecx,[ebp+8]         ; v
// nop dword ptr [eax]
// loop:
// 3908 740f              cmp [eax],ecx / je found
// 42 83c004 3bd6 7cf4    inc edx / add eax,4 / cmp edx,esi / jl loop
// ret0: 33c0 5e 5d c20400 xor eax,eax / pop esi / pop ebp / ret 4
// found: b801000000 5e 5d c20400 mov eax,1 / pop esi / pop ebp / ret 4
// ```
//
//@witness func=0x00423FC0 kind=thiscall
int SearchList47::contains(int v) {
    int n = count;
    for (int i = 0; i < n; ++i) {
        if (items[i] == v) return 1;
    }
    return 0;
}

// ===========================================================================
// 2. 6-float 向量相加 + 4 个 byte 截断（0x00428320，137 字节）
// ===========================================================================
//
// ```asm
// 558bec 8b450c 33d2 56 57  mov eax,[ebp+0xc] / xor edx,edx / push esi,edi
// 8b7d08                    mov edi,[ebp+8]     ; out
// f30f1000 ...              out->v[i] = this->v[i] + other->v[i]（6 组手写展开）
// 66660f1f840000000000      nop（对齐）
// loop: f30f2c0e 8d7604 884c1718 42 83fa04 7cef
//        cvttss2si ecx,[esi] / lea esi,[esi+4] / mov [edi+edx+0x18],cl / inc edx / cmp edx,4 / jl
// 8bc7 5f 5e 5d c20800      mov eax,edi / pop edi / pop esi / pop ebp / ret 8
// ```
//
// ★ 6 个 float 的加法必须写成 6 句独立赋值：用 `for (i = 0; i < 6; ++i)` 时 v142 会把它
//   完全展开（字节仍一致），但 G3 会看到「源码 2 个循环 vs 二进制 1 条回边」判失败。
//
//@witness func=0x00428320 kind=thiscall
VecSix47* VecSix47::add(VecSix47* out, const VecSix47* other) {
    out->v[0] = v[0] + other->v[0];
    out->v[1] = v[1] + other->v[1];
    out->v[2] = v[2] + other->v[2];
    out->v[3] = v[3] + other->v[3];
    out->v[4] = v[4] + other->v[4];
    out->v[5] = v[5] + other->v[5];
    for (int i = 0; i < 4; ++i) out->bytes[i] = (unsigned char)(int)out->v[i + 2];
    return out;
}
