#pragma once

/**
 * 第 44 批：8 个成员 / 静态成员函数（逐字节 MATCH）。
 *
 * | 地址 | 长度 | 形态 | flags |
 * |---|---:|---|---|
 * | `0x00417640` | 63 | 成员：沿 next 走到尾，再挂接新节点 | /O2 |
 * | `0x004243E0` | 82 | 成员：条件释放 + 清字段 + 自旋等待循环 | /O2 |
 * | `0x004342A0` | 43 | 静态 __stdcall：按 key 遍历链表查找（第 2 参未用）| /O2 |
 * | `0x0045C8D0` | 89 | 静态：三个全局对象虚调用释放并置空 | /O2 |
 * | `0x0049BACE` | 22 | 成员：游标取字节，到尾返回 -1 | /O2 |
 * | `0x0049CA8E` | 30 | 成员：读当前字符，'w' 前进游标，'C'/'S' 置标志 | /O1 |
 * | `0x00492815` | 29 | 静态：按 limit 阈值返回宽/窄字段 | /O2 |
 * | `0x004A2CA8` | 20 | 成员：条件清 flag + 三字段清零 | /O1 |
 *
 * 要点：
 * - `0x0042CB0` 一族的 `flag` 重置写法在本批不适用（那是另一编译器选择）；本批各函数均用最朴素写法通过。
 * - `0x004243E0` 的尾部 `while (f5b4 != 0) { f544 = 0; }` 是自旋等待，循环体没有自增变量。
 * - `0x00492815`：`if (lim->limit <= 0x80) return narrow; return wide;`（顺序反了会变 `jle` 布局）。
 * - `0x0049BACE`：`if (cur == end) return -1; return *cur++;`。
 * - `0x0049CA8E`：`/O1` 才有 `... 7508 ... eb08` 的布局（/O2 为 33 字节）。
 */

struct TreeLink {
    char unknown_0[4];
    TreeLink* next;
    TreeLink* prev;
    TreeLink* last;
};

struct TreeList {
    char unknown_0[4];
    TreeLink* next;
    TreeLink* prev;
    TreeLink* last;
    void append(TreeLink* node);
};

struct WaitCls {
    char unknown_0[0x2c];
    int f2c;
    char unknown_1[0x514];
    int f544;
    char unknown_2[0x6c];
    int f5b4;
    char unknown_3[0x10];
    void* f5c8;
    int f5cc;
    void wait();
};

struct FindNode {
    char unknown_0[8];
    FindNode* next;
    char unknown_1[0x7c];
    int key;
};

struct FindHolder {
    char unknown_0[0x14];
    FindNode* head;
};

struct NodeFinder {
    static FindNode* __stdcall run(int key, int unused);
};

struct VBase {
    virtual void m0();
    virtual void m1();
    virtual void release(VBase* self);
};

struct VReleaser {
    static void run();
};

struct ByteStream {
    char unknown_0[4];
    unsigned char* end;
    unsigned char* cur;
    int getByte();
};

struct CharParser {
    char unknown_0[8];
    char* ptr;
    char unknown_1[0x18];
    unsigned char flag;
    void scan();
};

struct LimitBox {
    char unknown_0[4];
    int limit;
};

struct WideValue {
    char unknown_0[8];
    int wide;
};

struct NarrowValue {
    char unknown_0[8];
    signed char narrow;
};

struct LimitReader {
    static int run(WideValue* o, int unused, LimitBox* lim);
};

struct ClearSlot {
    char unknown_0[8];
    int f8;
    int fc;
    int f10;
    unsigned char flag;
    void clear();
};

extern void release_field(void*);
extern FindHolder* g_find_holder;
extern VBase* g_vobj1;
extern VBase* g_vobj2;
extern VBase* g_vobj3;
