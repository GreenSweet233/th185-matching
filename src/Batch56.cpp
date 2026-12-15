#include "Batch56.hpp"

// ===========================================================================
// 1. 表分发 setter（0x004179B0，57 字节）
// ===========================================================================
//
// ```asm
// 558bec 57 8bf9          push ebp / mov ebp,esp / push edi / mov edi,ecx
// 8b87 e0050000           mov eax,[edi+0x5e0]
// 85c0 741b               test eax,eax / je direct
// 8b0485 f85c4b00         mov eax,[eax*4+0x4b5cf8]
// 56 8b7508 8bd6 ffd0     push esi / mov esi,[ebp+8] / mov edx,esi / call eax
// 89b7 94040000           mov [edi+0x494],esi
// 5e 5f 5d c20400         pop esi / pop edi / pop ebp / ret 4
// direct: 8b4508 8987 94040000 ... ret 4
// ```
//
//@witness func=0x004179B0 kind=thiscall
void DispatchTableProbe56::set(int v) {
    if (index != 0) g_dispatch_table56_4b5cf8[index](this, v);
    value = v;
}
