#pragma once

/**
 * 第 68 批：链表所有权释放循环（0x00433980，51B，/O2）。
 * 结构：Node { payload(+0); next(+4) }；owner 的 head 在 +0x1220。
 * 循环：先取 next，再释放 payload（0x1208 字节）与 node 自身（0x10 字节），
 * 两次调用同一 helper_48f711（cdecl，两个参数，最后统一 add esp,0x10）。
 */

extern void helper_48f711(void*, int);

struct NodeProbe68 {
    void* payload;
    NodeProbe68* next;
};

struct ListOwnerProbe68 {
    char unknown_0[0x1220];
    NodeProbe68* head;
    void release_list();
};
