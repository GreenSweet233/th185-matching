#include "Batch31.hpp"

// ===========================================================================
// 1. 槽位初始化 —— 4 个展开 + 12 个循环（同 Batch24 的 0x00460800 一族）
// ===========================================================================
//
// 原版字节（84 字节）：
//
// ```asm
// c781 54070000 01000000  mov  dword [ecx+0x754], 1
// 8d81 540b0000           lea  eax, [ecx+0xB54]
// c781 54080000 01000000  mov  dword [ecx+0x854], 1
// c781 54090000 01000000  mov  dword [ecx+0x954], 1
// c781 540a0000 01000000  mov  dword [ecx+0xA54], 1
// b9 0c000000             mov  ecx, 0xC
// 0f1f4000                nop  dword [eax]
// 660f1f840000000000      nop  word [eax+eax]
// loop:
// c700 01000000           mov  dword [eax], 1
// 8d80 00010000           lea  eax, [eax+0x100]
// 83e901                  sub  ecx, 1
// 75ef                    jne  loop
// c20400                  ret  4
// ```
//
// 语义：16 个 0x100 字节的槽位，从 +0x754 起；
//   - 前 4 个（+0x754 / +0x854 / +0x954 / +0xA54）**展开**写 1
//   - 后 12 个（从 +0xB54 起）用 do-while 循环写 1
//
// ★ 关键 1：`ret 4` → 有 1 个栈参数（`int unused`）。
//   不加参数会生成 `c3`，短 2 字节。
// ★ 关键 2：必须是 do-while（`sub ecx,1 / jne` 在循环末尾）。
// ★ 关键 3：前 4 个写的顺序必须是 `+0x754, +0x854, +0x954, +0xA54` —— 但是
//   注意原版把 `lea eax,[ecx+0xb54]` 插在第一个 mov 之后！
//
//@witness func=0x004607A0 kind=thiscall
void SlotBlock2::reset(int unused) {
    (void)unused;
    slots[0][0] = 1;
    slots[1][0] = 1;
    slots[2][0] = 1;
    slots[3][0] = 1;
    int* p = &slots[4][0];
    int c = 12;
    do {
        *p = 1;
        p = reinterpret_cast<int*>(reinterpret_cast<char*>(p) + 0x100);
        --c;
    } while (c != 0);
}