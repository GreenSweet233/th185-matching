#pragma once

/**
 * 第 40 批：5 个成员 / 静态成员小函数。
 *
 * | 地址 | 长度 | 形态 | flags |
 * |---|---:|---|---|
 * | `0x00409010` | 48 | 成员：__stdcall 合并检查 → 更新字段 → 调成员 | /O2 |
 * | `0x0044E720` | 55 | 静态 __stdcall：遍历链表，条件虚调用（vtable +0x28）| /O2 |
 * | `0x0048A8D0` | 48 | 成员：按 id 查找，命中后整块拷贝 12 字节数据 | /O2 |
 * | `0x0048A900` | 37 | 成员：按 index 查表，命中后调度（ecx=目标）| /O2 |
 * | `0x0048B2C0` | 51 | 成员：状态为 1 时关闭句柄并置 -1，然后释放自身 | /O2 |
 *
 * 要点：
 * - `0x0044E720`：字段偏移 next=+8、state=+0x10；用虚拟成员 `method`（第 11 个虚函数）
 *   才有 `call dword [eax+0x28]`；返回 `__stdcall`（ret 8）。循环里先把 next 存局部，
 *   编译器才把 next 留 esi、当前节点留 ecx。
 * - `0x00409010`：`combine_values` 是 `__stdcall`（调用后无 `add esp`）；条件写 `if (r != 0)`
 *   才会把失败出口放到函数尾部（`je` 前跳）。
 * - `0x0048A8D0`：12 字节聚合整体赋值 → `movq xmm0` + `mov`。
 * - `0x0048B2C0`：签名是标量删除析构器形态（1 个未用栈参、ret 4、返回 this）。
 */

struct AddSlot {
    char unknown_0[0x7c];
    void* field;
    int add(void* value);
    void update();
};

struct VirtualListNode {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void method(void*, int);
    char unknown_0[4];
    VirtualListNode* next;
    int unknown_4;
    int flag;
};

struct VirtualListHolder {
    char unknown_0[0x14];
    VirtualListNode* head;
};

struct ListProcessor {
    static int __stdcall process(void* arg, int unused);
};

struct DataRecord {
    int a;
    int b;
    int c;
};

struct DataObj {
    char unknown_0[0x5f0];
    DataRecord data;
};

struct DataManager {
    DataObj* find(int);
};

struct DataSlot {
    int id;
    void apply(const DataRecord* d);
};

struct DispatchEntry {
    int method(void* self, void* arg);
};

struct DispatchMgr {
    char unknown_0[0x312072c];
    DispatchEntry* table[1024];
};

struct DispatchCaller {
    char unknown_0[0x1c];
    int index;
    void call(void* arg);
};

struct Destroyable {
    char unknown_0[0x78];
    int state;
    char unknown_1[0x10];
    int handle;
    void* destroy(unsigned flags);
};

extern int __stdcall combine_values(void*, void*);
extern VirtualListHolder* g_list_holder;
extern DataManager* g_data_manager;
extern DispatchMgr* g_dispatch_mgr;
extern void (__stdcall *g_close_handle)(int);
extern void free_object(void*, unsigned);
