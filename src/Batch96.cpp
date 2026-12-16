#include "Batch96.hpp"

// ===========================================================================
// 0x0044CE20：PopupManager 风格删除析构（size 0x180，common cleanup）
// ===========================================================================
//@witness func=0x0044CE20 kind=thiscall
Manager96* Manager96::destroy_popup_180(int flags) {
    g_UpdateFuncRegistry96->unregister_locked(on_tick);
    g_UpdateFuncRegistry96->unregister_locked(on_draw);
    g_manager_global96 = 0;
    common_45c930();
    operator_delete_48f711(this, 0x180);
    return this;
}

// ===========================================================================
// 0x0045D350：PopupManager 风格删除析构（size 0x138，common cleanup）
// ===========================================================================
//@witness func=0x0045D350 kind=thiscall
Manager96* Manager96::destroy_popup_138(int flags) {
    g_UpdateFuncRegistry96->unregister_locked(on_tick);
    g_UpdateFuncRegistry96->unregister_locked(on_draw);
    g_manager_global96 = 0;
    common_45c930();
    operator_delete_48f711(this, 0x138);
    return this;
}

// ===========================================================================
// 0x00469A20：带 +0x18 子对象析构的删除析构（size 0x1044）
// ===========================================================================
//@witness func=0x00469A20 kind=thiscall
Manager96* Manager96::destroy_subobject_1044(int flags) {
    g_UpdateFuncRegistry96->unregister_locked(on_tick);
    g_UpdateFuncRegistry96->unregister_locked(on_draw);
    g_manager_global96 = 0;
    subobject_destroy_96((char*)this + 0x18);
    operator_delete_48f711(this, 0x1044);
    return this;
}

// ===========================================================================
// 0x00459220：无 common cleanup 的删除析构（size 0x74）
// ===========================================================================
//@witness func=0x00459220 kind=thiscall
Manager96* Manager96::destroy_popup_74(int flags) {
    g_UpdateFuncRegistry96->unregister_locked(on_tick);
    g_UpdateFuncRegistry96->unregister_locked(on_draw);
    g_manager_global96 = 0;
    operator_delete_48f711(this, 0x74);
    return this;
}

// ===========================================================================
// 0x004218E0：无 common cleanup 的删除析构（size 0x248）
// ===========================================================================
//@witness func=0x004218E0 kind=thiscall
Manager96* Manager96::destroy_popup_248(int flags) {
    g_UpdateFuncRegistry96->unregister_locked(on_tick);
    g_UpdateFuncRegistry96->unregister_locked(on_draw);
    g_manager_global96 = 0;
    operator_delete_48f711(this, 0x248);
    return this;
}

// ===========================================================================
// 0x00470B80：无 common cleanup 的删除析构（size 0x244）
// ===========================================================================
//@witness func=0x00470B80 kind=thiscall
Manager96* Manager96::destroy_popup_244(int flags) {
    g_UpdateFuncRegistry96->unregister_locked(on_tick);
    g_UpdateFuncRegistry96->unregister_locked(on_draw);
    g_manager_global96 = 0;
    operator_delete_48f711(this, 0x244);
    return this;
}
