#include "Batch58.hpp"

// ===========================================================================
// 1. 四段布尔检查链（0x0048F795，57 字节，/O1）
// ===========================================================================
//
// 558bec 837d0800 7507 c605886f4d0001        if (flag == 0) g=1
// e8...                                      f1()
// e8... 84c0 7504 32c0 5d c3                 if (!f2()) return false
// e8... 84c0 750a 6a00 e8... 59 ebe9          if (!f3()) { f4(0); goto retfalse; }
// b001 5d c3                                return true
//
//@witness func=0x0048F795 kind=cdecl
bool __cdecl BootOkProbe58(int flag) {
    if (flag == 0) g_4d6f88 = 1;
    f1_490084();
    if (!f2_49117e()) return false;
    if (!f3_49eb60()) {
        f4_49119d(0);
        return false;
    }
    return true;
}
