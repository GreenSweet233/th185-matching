#pragma once

/**
 * 第 35 批：8 个函数（9 个地址）。
 *
 * | 地址 | 长度 | 形态 | flags |
 * |---|---:|---|---|
 * | `0x00490B82` | 9 | 取返回值 + 0x10 | /O2 |
 * | `0x00491F06` | 31 | 比较取反（== 0）| /O1 |
 * | `0x0048A7B0` | 17 | 成员调用转发（__stdcall 被调）| /O2 |
 * | `0x004A32BD` | 19 | 嵌套调用 | /O1 |
 * | `0x00493B5A` | 31 | 出错报错 + false | /O2 |
 * | `0x00492344` | 16 | 成员函数指针转发（1 栈参）| /O2 |
 * | `0x00492354` | 19 | 成员函数指针转发（2 栈参）| /O2 |
 * | `0x0049D001`+`0x0049D023` | 34 | 双字段校验（unsigned）| /O2 |
 *
 * 关键教训：
 * - 成员函数指针调用：`ecx = a` + 栈参数（`(a->*fn)(c)`），不是 `__fastcall`。
 * - `ja` vs `jg` → 字段类型是 `unsigned`。
 * - `if (!chk()) {... return false;} return true;` 才能得到 `jne` 布局。
 * - 成员字段在 +4 → struct 前面必须有字段（`&f4` 要 `lea eax,[ecx+4]`）。
 */

struct EqSlot {
    char unknown_0[4];
    int f4;
    bool eq(void* p);
};

struct CallSlot {
    int f0;
    void call(int a);
};

struct DblSlot {
    char unknown_0[4];
    unsigned f4;
    unsigned f8;
    bool check();
};

struct CbObj {
    int __thiscall m(int);
};

struct CbObj2 {
    int __thiscall m(int, int);
};

typedef int (CbObj::*MP1)(int);
typedef int (CbObj2::*MP2)(int, int);

struct MemberCaller {
    static int __stdcall call1(void* a, MP1 fn, int c);
    static int __stdcall call2(void* a, MP2 fn, int c, int d);
};

extern int cmp_pair(void*, void*);
extern void __stdcall emit_pair(int, int);
extern bool check_pre();
extern unsigned* err_slot();
extern void notify_zero5();
extern char* fn_491512();
extern void* alloc_one(void*);
extern void consume_one(void*);