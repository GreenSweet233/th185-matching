#include "Batch61.hpp"

// ===========================================================================
// 1. bool 位域检查 + helper(8,0)（0x0049443F，31 字节，/O2）
// ===========================================================================
//
// 8b5120 8bc2 c1e805 a801 7409    bool bit = flags & 0x20; (shr eax,5; test al,1)
// 81ca80000000 895120              flags |= 0x80
// 6a00 6a08 e8... c3               helper(8,0); return
//
//@witness func=0x0049443F kind=thiscall
bool BitFlagProbe61::check() {
    bool bit = flags & 0x20;
    if (bit) flags |= 0x80;
    return helper_49427a(8, 0);
}
