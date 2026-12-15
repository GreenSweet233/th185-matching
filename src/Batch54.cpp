#include "Batch54.hpp"

// ===========================================================================
// 1. count 个 int 中的最小非零值（0x0041F860，54 字节）
// ===========================================================================
//
// ```asm
// 56 57 8bf9               push esi / push edi / mov edi,ecx
// e8 37000000              call 0x41f8a0
// 8bb7 400a0000            mov esi,[edi+0xa40]     ; count
// b8 9f860100              mov eax,99999           ; best
// 85f6 7e1b                test esi,esi / jle ret
// 8d8f 440e0000            lea ecx,[edi+0xe44]     ; values
// 6690                     nop
// loop:
// 8b11 3bc2 7e05           mov edx,[ecx] / cmp eax,edx / jle next
// 85d2 0f45c2              test edx,edx / cmovne eax,edx
// next: 83c104 83ee01 75ed add ecx,4 / sub esi,1 / jne loop
// 5f 5e c3                 pop edi / pop esi / ret
// ```
//
//@witness func=0x0041F860 kind=thiscall
int MinFinderProbe54::findMin() {
    helper();
    int n = count;
    int best = 99999;
    for (int i = 0; i < n; ++i) {
        int v = values[i];
        if (best > v && v != 0) best = v;
    }
    return best;
}
