#pragma once

/**
 * 第 42 批：10 个成员 / 静态成员函数（全部 /O2，逐字节 MATCH）。
 *
 * | 地址 | 长度 | 形态 |
 * |---|---:|---|
 * | `0x00402CB0` | 61 | 成员：初始化流对象，6 参 helper 填充 |
 * | `0x004090F0` | 70 | 静态 __stdcall：虚调用收集 id 到数组，-1 结尾 |
 * | `0x00428410` | 48 | 静态 __stdcall：基类初始化 + 两字段清零 + reset |
 * | `0x00429C10` | 30 | 成员：3 参 cdecl helper 初始化 + 写 float 8.0f |
 * | `0x004315F0` | 64 | 成员：两次释放 + 0x400 项表首字段置 -1 |
 * | `0x004480D0` | 39 | 成员：函数表调用 + 状态置 5 |
 * | `0x004737D0` | 45 | 构造函数：vtable + 8 字节 pair 清零 + 拷贝助手 |
 * | `0x0048A6B0` | 75 | 成员：递归标记链表（字段 +0x538 标志 / +0x598 head）|
 * | `0x00493FAD` | 43 | 成员：解析游标取 int，负值则置标志并取反 |
 * | `0x0045DF60` | 74 | 成员：累加两字段，再对管理器节点做函数表调用 |
 *
 * 要点：
 * - `0x004737D0`：8 字节聚合成员在构造函数初始化列表里写 `pair()` →
 *   `xorps xmm0,xmm0; movq [eax],xmm0`；逐个写 0 或 `pair{0,0}` 都不行。
 * - `0x004090F0`：目标虚调用是 `[eax+0x3c]` → 前面要有 15 个虚函数。
 * - `0x00493FAD`：flags 在 +0x20、value 在 +0x24、mode 在 +0x31（中间 9 字节）。
 * - 其余几个（`0x00408450` 等）需要局部指针拷一份全局指针，编译器才跨调用留在寄存器里。
 */

struct StreamObj {
    char unknown_0[4];
    int f4;
    char unknown_1[4];
    int f_c;
    int f_10;
    char unknown_2[4];
    void* f_18;
    void base_init();
    void init(void* a, void* b);
};

struct CounterBase {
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
    virtual void m10();
    virtual void m11();
    virtual void m12();
    virtual void m13();
    virtual void m14();
    virtual int getId();
};

struct CounterNode {
    CounterBase* obj;
    CounterNode* next;
};

struct CounterHolder {
    char unknown_0[0x1c];
    CounterNode* head;
};

struct IdCollector {
    static int __stdcall run(int* out);
};

struct InitObj {
    char unknown_0[0x5bc];
    int f5bc;
    int f5c0;
    void reset();
};

struct InitHelper {
    static void __stdcall run(InitObj* o, int a);
};

struct FloatInitObj {
    char unknown_0[0x2c];
    float f;
    FloatInitObj* init();
};

struct ResetEntry {
    int first;
    char unknown_4[0x1c];
};

struct ResetManager {
    char unknown_0[0x3120748];
    int a;
    int b;
    void release(int);
};

struct ResetTableOwner {
    char unknown_0[0x1040];
    ResetEntry table[0x400];
    void reset();
};

struct TableCaller {
    char unknown_0[0x494];
    int state;
    char unknown_1[0x148];
    unsigned index;
    char unknown_2[4];
    void f();
};

struct ClonePair {
    int a;
    int b;
};

struct CloneSource {
    char unknown_0[4];
    int data[2];
};

struct CloneTarget {
    virtual void vmethod();
    ClonePair pair;
    CloneTarget(const CloneSource* src);
};

struct MarkTreeNode {
    MarkTreeNode* child;
    MarkTreeNode* next;
    char unknown_0[0x530];
    unsigned flags;
    char unknown_1[0x5c];
    MarkTreeNode* list;
};

struct MarkOwner {
    void mark(MarkTreeNode* node);
};

struct TokenParser {
    int unknown_0[5];
    int* cursor;
    int unknown_1[2];
    int flags;
    int value;
    char unknown_2[9];
    unsigned char mode;
    bool parse();
};

struct AdvanceNode {
    char unknown_0[0x494];
    int state;
    char unknown_1[0x148];
    unsigned index;
    char unknown_2[4];
};

struct AdvanceHolder {
    char unknown_0[0x90];
    AdvanceNode* node;
};

struct AdvanceCls {
    char unknown_0[0x6c];
    int a;
    int b;
    void advance(int v);
};

extern int helper6(int, int, void*, void*, int, void*);
extern CounterHolder* g_counter_holder;
extern void __stdcall init_base(InitObj*, int);
extern void __cdecl helper3(FloatInitObj*, void*, int);
extern ResetManager* g_reset_manager;
extern void (__fastcall *g_advance_table[])(void*, int);
extern void __cdecl copy_thing(const void*, void*);
extern bool __stdcall parse_other(int*);
extern AdvanceHolder* g_advance_holder;
