#pragma once

/**
 * 第 69 批：manager 查找 + flag 置/清 + 链表遍历（0x48A7D0 / 0x48A810，各 49B，/O2）。
 *
 * 字段：Entry flags=+0x534、list=+0x598；Node{Source* source; Node* next;}。
 * Cls::disable 以 key 调 Manager::find，成功后改 flags bit1，再沿 list 遍历：
 * n = n->source->method()->next。
 */

struct EntryProbe69;
struct NodeProbe69;

struct SourceProbe69 {
    NodeProbe69* method();
};

struct NodeProbe69 {
    SourceProbe69* source;
    NodeProbe69* next;
};

struct ManagerProbe69 {
    EntryProbe69* find(void* key);
};

struct EntryProbe69 {
    char unknown_0[0x534];
    unsigned flags;
    char unknown_1[0x598 - 0x538];
    NodeProbe69* list;
};

struct ClsProbe69A {
    void* key;
    void disable();
};

struct ClsProbe69B {
    void* key;
    void disable();
};

extern ManagerProbe69* g_529e88;
