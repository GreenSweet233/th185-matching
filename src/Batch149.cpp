#include "Batch149.hpp"

// ===========================================================================
// 0x00493FE0（92 字节，/O2 /hotpatch /arch:IA32）
// 12 路 switch 返回位掩码；越界返回 0。目标含 8bff hotpatch 序言与跳转表。
// ===========================================================================
//@witness func=0x00493FE0 kind=cdecl
unsigned int __cdecl mask_switch_493fe0(unsigned idx) {
    switch (idx) {
    case 0: return 4;
    case 1: return 1;
    case 2: return 2;
    case 3: return 4;
    case 4: return 8;
    case 5: return 8;
    case 6: return 4;
    case 7: return 4;
    case 8: return 0;
    case 9: return 4;
    case 10: return 4;
    case 11: return 8;
    default: return 0;
    }
}
