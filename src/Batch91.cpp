#include "Batch91.hpp"

// ===========================================================================
// 按 anm 文件禁用 VM（0x0048A700，131 字节，/O2）
// ===========================================================================
//@witness func=0x0048A700 kind=thiscall
void AnmManager91::disable_vms_from_anm_file(AnmLoaded91* anm) {
    if (anm == 0) return;
    ListNode91* node = world_list_head;
    for (; node != 0; ) {
        ListNode91* next = node->next;
        AnmVm91* vm = node->entry;
        if (vm->field_1c == anm->slot_num || vm->field_20 == anm->slot_num) {
            vm->flags = (vm->flags & ~0x100u) | 0x80u;
        }
        node = next;
    }
    node = ui_list_head;
    for (; node != 0; ) {
        ListNode91* next = node->next;
        AnmVm91* vm = node->entry;
        if (vm->field_1c == anm->slot_num || vm->field_20 == anm->slot_num) {
            vm->flags = (vm->flags & ~0x100u) | 0x80u;
        }
        node = next;
    }
}
