#include "Batch160.hpp"

// ===========================================================================
// 0x00492290（20 字节，/MT /O2 /GS- /Oy-；/O1 同形）
// call 0x491512; cmp [eax+0x18],0; jle +8; call 0x491512; dec [eax+0x18]; ret。
// counter>0 时按状态对象重新取址并自减；末尾 cc + 0x4922A4 call 0x49EF20
// 是 ret 之后的不可达冷块，不属本函数。
// ===========================================================================
namespace {
struct State92290_160 {
    char unknown_0[0x18];
    int counter;
};
}

//@witness func=0x00492290 kind=cdecl
void __cdecl dec_92290_160() {
    State92290_160* st = (State92290_160*)get_491512_160();
    if (st->counter > 0) ((State92290_160*)get_491512_160())->counter--;
}
