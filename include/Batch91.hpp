#pragma once

/**
 * 第 91 批：AnmManager::disable_vms_from_anm_file（0x0048A700，131B，/O2）。
 * 遍历 world/ui 两条 VM 链表，按 anm slot 匹配并标记删除。
 */

struct AnmLoaded91 {
    int slot_num;
};
struct AnmVm91 {
    char unknown_0[0x1c];
    int field_1c;
    int field_20;
    char unknown_1[0x514];
    unsigned int flags;
};
struct ListNode91 {
    AnmVm91* entry;
    ListNode91* next;
};
struct AnmManager91 {
    char unknown_0[0x6f0];
    ListNode91* world_list_head;
    char unknown_after_world[4];
    ListNode91* ui_list_head;
    void disable_vms_from_anm_file(AnmLoaded91* anm);
};
