#include "Batch93.hpp"

extern "C" void __stdcall interrupt_tree_48a540(int id, int mode);

// ===========================================================================
// 开始关卡选项（0x0041CB00，120 字节，/O2）
// ===========================================================================
//@witness func=0x0041CB00 kind=thiscall
void Player93::start_stage_options() {
    flags &= ~2;
    for (int i = 0; i < 4; i++) {
        interrupt_tree_48a540(main_options[i].id_a, 2);
        interrupt_tree_48a540(main_options[i].id_b, 2);
    }
    for (int i = 0; i < 12; i++) {
        interrupt_tree_48a540(subseason_options[i].id_a, 2);
        interrupt_tree_48a540(subseason_options[i].id_b, 2);
    }
    time_since_stage_end = 0;
}
