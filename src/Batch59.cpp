#include "Batch59.hpp"

// ===========================================================================
// 1. 游标推进 + 结果钳位（0x00493C07，38 字节，/O1 /arch:IA32）
// ===========================================================================
//
// ```asm
// 8079312a                    cmp byte [ecx+0x31], 0x2a
// 8d5128                      lea edx, [ecx+0x28]
// 7407                        je +7
// 52 e8... c3                 push edx / call helper_493995 / ret
// 83411404                    add dword [ecx+0x14], 4
// 8b4114 8b40fc              mov eax,[ecx+0x14] / mov eax,[eax-4]
// 8902 85c0 7903 830aff       mov [edx],eax / test eax,eax / jns +3 / or dword [edx],-1
// b001 c3                     mov al,1 / ret
// ```
//
//@witness func=0x00493C07 kind=thiscall
bool CursorClsProbe59::step() {
    if (tag != 0x2a) return helper_493995(&result);
    cursor += 4;
    int value = *reinterpret_cast<int*>(cursor - 4);
    result = value;
    if (value < 0) result = -1;
    return true;
}
