#include "Batch151.hpp"

// ===========================================================================
// 0x0049BE34（116 字节，/O1 /hotpatch /arch:IA32）
// 按 +0x48 的 kind 分派（switch 跳转表 0x49BE80，10 项）：
//   0/1/8 -> call_c151(n)；2..6 -> call_bf6a(x, y)；7 -> call_bed8()；9 -> call_bda6()
// 其余返回 false。case 顺序必须 0,1,8,2..6 才能复现表项顺序（0x49BE43..）。
// ===========================================================================
//@witness func=0x0049BE34 kind=thiscall
bool Disp151::dispatch() {
    switch (kind) {
    case 0: return call_c151(0);
    case 1: return call_c151(1);
    case 8: return call_c151(8);
    case 2: return call_bf6a(0, 1);
    case 3: return call_bf6a(0xa, 1);
    case 4: return call_bf6a(8, 0);
    case 5: return call_bf6a(0xa, 0);
    case 6: return call_bf6a(0x10, 0);
    case 7: return call_bed8();
    case 9: return call_bda6();
    default: return false;
    }
}
