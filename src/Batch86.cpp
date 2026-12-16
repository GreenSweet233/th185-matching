#include "Batch86.hpp"

// ===========================================================================
// 注销 on_tick/on_draw 回调的方法（0x00478690，176 字节，/O2）
// ===========================================================================
//@witness func=0x00478690 kind=thiscall
void Owner86::cleanup() {
    g_UpdateFuncRegistry86->unregister_locked(on_tick);
    g_UpdateFuncRegistry86->unregister_locked(on_draw);
}
