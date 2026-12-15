#include "Batch53.hpp"

// ===========================================================================
// 1. 负数 f4 短路的两级指针查表（0x00490B07，37 字节）
// ===========================================================================
//
// ```asm
// 558bec                    push ebp / mov ebp,esp
// 8b4d0c 8b5508             mov ecx,[ebp+0xc] ; table  / mov edx,[ebp+8] ; offset
// 56                        push esi
// 8b01 8b7104 03c2          mov eax,[ecx] / mov esi,[ecx+4] / add eax,edx
// 85f6 780d                 test esi,esi / js ret
// 8b4908                    mov ecx,[ecx+8]
// 8b1416                    mov edx,[esi+edx]
// 8b0c0a                    mov ecx,[edx+ecx]
// 03ce 03c1                 add ecx,esi / add eax,ecx
// 5e 5dc3                   pop esi / pop ebp / ret
// ```
//
//@witness func=0x00490B07 kind=cdecl
int __cdecl LookupProbe53::run(int offset, const LookupTable53* table) {
    int result = table->f0 + offset;
    int origin = table->f4;
    if (origin >= 0) {
        int index = table->f8;
        int value = *reinterpret_cast<const int*>(origin + offset);
        int word = *reinterpret_cast<const int*>(value + index);
        result += word + origin;
    }
    return result;
}
