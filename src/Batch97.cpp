#include "Batch97.hpp"

// ===========================================================================
// 0x00441690：单回调删除析构（+8 回调，delete 0x38）
// ===========================================================================
//@witness func=0x00441690 kind=thiscall
Holder97* Holder97::destroy_38(int flags) {
    g_UpdateFuncRegistry97->unregister_locked(at8);
    g_holder_global97 = 0;
    operator_delete_48f711(this, 0x38);
    return this;
}

// ===========================================================================
// 0x004777B0：单回调删除析构（+4 回调，delete 0x10）
// ===========================================================================
//@witness func=0x004777B0 kind=thiscall
Holder97* Holder97::destroy_10(int flags) {
    g_UpdateFuncRegistry97->unregister_locked(at4);
    g_holder_global97 = 0;
    operator_delete_48f711(this, 0x10);
    return this;
}
