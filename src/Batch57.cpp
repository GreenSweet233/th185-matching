#include "Batch57.hpp"

// ===========================================================================
// 1. 槽位 setter（0x00440C20，21 字节）
// ===========================================================================
//
// ```asm
// 558bec                  push ebp / mov ebp,esp
// 8b5508                  mov edx,[ebp+8] ; idx
// 83496401                or dword [ecx+0x64],1
// 8b450c                  mov eax,[ebp+0xc] ; value
// 89449154                mov [ecx+edx*4+0x54],eax
// 5dc20800                pop ebp / ret 8
// ```
//
//@witness func=0x00440C20 kind=thiscall
int SlotSetProbe57::set(int idx, int value) {
    flags |= 1;
    values[idx] = value;
    return value;
}
