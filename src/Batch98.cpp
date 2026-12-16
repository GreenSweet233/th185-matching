#include "Batch98.hpp"

// ===========================================================================
// 0x0045E320：25 个子对象清理循环 + 删除析构（delete size 0x400）
// ===========================================================================
//@witness func=0x0045E320 kind=thiscall
Holder98* Holder98::destroy_big(int flags) {
    g_UpdateFuncRegistry98->unregister_locked(cb4);
    g_UpdateFuncRegistry98->unregister_locked(cb8);
    for (int i = 0; i < 25; i++) {
        Child98* p = items[i];
        if (p != 0) {
            destroy_child_467550(p);
            operator_delete_48f711(p, 0x394);
        }
    }
    g_holder_global98 = 0;
    operator_delete_48f711(this, 0x400);
    return this;
}
