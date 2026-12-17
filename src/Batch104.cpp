#include "Batch104.hpp"

// ===========================================================================
// Manager104::destroy_big（0x00461260，251 字节，/O2）
// ===========================================================================
// 目标 251 字节与 v142 重建逐字节相同。关键：全局 0x529e88 的解引用采用成员方法
// 调用形式 `g_d3dptr_529e88->release_field(g_d3dptr_529e88->field)`，才得到
// `mov ecx,[0x529e88]; ... push [ecx+0x3120750]; call 0x48a700`（thiscall，无 add esp）；
// 若写成自由函数并传参会产生 mov eax 与额外 add esp,4（差 1 字节 / 寄存器）。
//@witness func=0x00461260 kind=thiscall
Manager104* Manager104::destroy_big(int flags) {
    g_UpdateFuncRegistry104->unregister_locked(on_tick);
    g_UpdateFuncRegistry104->unregister_locked(on_draw);
    g_manager_global104 = 0;
    g_d3dptr_529e88->release_field(g_d3dptr_529e88->field);
    if (ptr_48240 != 0) { free_49337f(ptr_48240); ptr_48240 = 0; }
    sub_destroy_4243e0(subobj_14);
    operator_delete_48f711(this, 0x482e4);
    return this;
}
