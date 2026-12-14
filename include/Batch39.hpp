#pragma once

#include "Batch38.hpp"

/**
 * 第 39 批：5 个含 call 的小函数（成员 / 静态成员）。
 *
 * | 地址 | 长度 | 形态 | flags |
 * |---|---:|---|---|
 * | `0x00408FE0` | 38 | 遍历链表，虚调用累加（vtable +0x20）| /O2 |
 * | `0x0049089C` | 36 | 链表头插（节点 { key, next }）| /O2 |
 * | `0x0048A880` | 34 | 清标志位后递归遍历（mark 的对称版）| /O2 |
 * | `0x00449440` | 44 | 非空时停止线程对象并释放 | /O2 |
 * | `0x0045AE10` | 35 | 全局对象上的 thiscall 调用（常量 this）| /O2 |
 *
 * 要点：
 * - 静态成员函数与自由函数生成同一套代码；但 check_bytes 只有成员路径才带入 hpp 类型，
 *   所以这里统一用 static 成员承载（且避免匿名 namespace 类型做参数时 .text 被丢弃）。
 * - `0x00408FE0` 的虚调用落在 `[edx+0x20]` → 目标方法前有 8 个虚函数。
 * - `0x00449440`：先把全局线程指针拷进局部变量，编译器才用 esi 跨调用保存。
 * - `0x0045AE10`：`mov ecx, imm` 来自固定地址的全局对象，`3 + bit` 是参数。
 */

struct CollectBase {
    virtual int m0();
    virtual int m1();
    virtual int m2();
    virtual int m3();
    virtual int m4();
    virtual int m5();
    virtual int m6();
    virtual int m7();
    virtual int collect();
};

struct CollectNode {
    CollectBase* obj;
    CollectNode* next;
};

struct CollectHolder {
    char unknown_0[0x1c];
    CollectNode* head;
};

struct CollectAll {
    static int run();
};

struct PushNode {
    int key;
    PushNode* next;
};

struct PushHolder {
    char unknown_0[0x24];
    PushNode* head;
};

struct ListPush {
    static PushNode* push_front(PushNode* node, int key);
};

struct ThreadObj {
    void stop();
};

struct ThreadCleanup {
    static void run();
};

struct PlanTarget {
    int method(int, int, void*);
};

struct PlanSubmit {
    static int run();
};

extern CollectHolder* g_collect_holder;
extern PushHolder* get_push_holder();
extern ThreadObj* g_thread;
extern int g_573E20;
extern void free2(void*, unsigned);
extern PlanTarget g_plan_target;
extern unsigned g_4D54E4;
