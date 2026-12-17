#include "Batch103.hpp"

extern "C" void __stdcall interrupt_tree_48a540(int id, int mode);

// ===========================================================================
// 结束/清理关卡选项（0x0041CA80，120 字节，/O2）—— 0x0041CB00 的镜像
// ===========================================================================
// 目标把 flags 的第 1 位置位（83 8b 9c 80 04 00 02 = or dword [ebx+0x4809c],2），
// 并对两组选项的每个 id 调用 interrupt_tree(id, 3)。循环结构与 0x0041CB00 相同。
//@witness func=0x0041CA80 kind=thiscall
void Player103::stop_stage_options() {
    flags |= 2;
    for (int i = 0; i < 4; i++) {
        interrupt_tree_48a540(main_options[i].id_a, 3);
        interrupt_tree_48a540(main_options[i].id_b, 3);
    }
    for (int i = 0; i < 12; i++) {
        interrupt_tree_48a540(subseason_options[i].id_a, 3);
        interrupt_tree_48a540(subseason_options[i].id_b, 3);
    }
    time_since_stage_end = 0;
}
