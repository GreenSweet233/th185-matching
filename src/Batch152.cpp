#include "Batch152.hpp"

// ===========================================================================
// 0x0049BDC0（116 字节，/O1 /GS- /Oy-）
// 按 +0x40 的 kind 分派（switch 跳转表 0x49BE0C，10 项）：
//   0/1/8 -> call_c109(n)；2..6 -> call_bf08(x, y)；7 -> call_bea8()；9 -> call_bd8e()
// 其余返回 false。case 顺序 0,1,8,2..6,7,9 决定表项顺序（0x49BDCF..）。
// ===========================================================================
//@witness func=0x0049BDC0 kind=thiscall
bool Disp152::dispatch() {
    switch (kind) {
    case 0: return call_c109(0);
    case 1: return call_c109(1);
    case 8: return call_c109(8);
    case 2: return call_bf08(0, 1);
    case 3: return call_bf08(0xa, 1);
    case 4: return call_bf08(8, 0);
    case 5: return call_bf08(0xa, 0);
    case 6: return call_bf08(0x10, 0);
    case 7: return call_bea8();
    case 9: return call_bd8e();
    default: return false;
    }
}
