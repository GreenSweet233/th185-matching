#include "Batch52.hpp"

// ===========================================================================
// 1. 两段 helper 转发（0x0045C9F0，37 字节）
// ===========================================================================
//
// ```asm
// 558bec                  push ebp / mov ebp,esp
// 8d4510 50               lea eax,[ebp+0x10] / push eax   ; &a3
// 6a00                    push 0
// ff750c                  push dword [ebp+0xc]          ; a2
// 6aff                    push -1
// ff7508                  push dword [ebp+8]            ; a1
// e8 ...                  call 0x45c9e0
// ff7004 ff30             push [eax+4] / push [eax]
// e8 ...                  call 0x49d214
// 83c41c 5d c3            add esp,0x1c / pop ebp / ret
// ```
//
//@witness func=0x0045C9F0 kind=cdecl
void __cdecl CallForwardProbe52::run(int first, int second, int third) {
    WrapperResult52* r = helperA_45c9e0(first, -1, second, 0, &third);
    helperB_49d214(r->f0, r->f4);
}
