#include "Batch108.hpp"

// ===========================================================================
// S2430::cleanup（0x00472430，128 字节，/O2）
// ===========================================================================
// 目标: push esi; mov esi,ecx; mov eax,[esi+0x114]; test eax,eax; je retfalse;
//       push [esi+0x118]; push eax; call [0x4af034]; push [esi+0x114]; call [0x4af030];
//       push [esi+0x11c]; call [0x4af038]; 然后写 f100=-1/f104=0/f108=0/f114=0/
//       f11c=0/f118=0/f120=0（注意 store 顺序 100,104,108,114,11c,118,120），
//       mov al,1; pop esi; ret。三次间接调用必须声明为 __stdcall 才没有 add esp,0x10。
//@witness func=0x00472430 kind=thiscall
bool S2430::cleanup() {
    if (f114 != 0) {
        g_fn34((int)f114, (int)f118);
        g_fn30(f114);
        g_fn38(f11c);
        f100 = -1;
        f104 = 0;
        f108 = 0;
        f114 = 0;
        f11c = 0;
        f118 = 0;
        f120 = 0;
        return true;
    }
    return false;
}