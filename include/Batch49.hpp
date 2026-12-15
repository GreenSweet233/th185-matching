#pragma once

/**
 * 第 49 批：4 个状态标志 setter（每个 55 字节，/O2，逐字节 MATCH）。
 *
 * | 地址 | 字段 | 旧值条件 | 新值 | 虚拟方法第 2 参 |
 * |---|---|---:|---:|---:|
 * | `0x0045AE80` | flagB28 | 1 | 1 | 0x1c |
 * | `0x0045AEC0` | flagB28 | 0 | 0 | 0x1c |
 * | `0x0045AF00` | flagB2c | 1 | 1 | 0x0e |
 * | `0x0045AF40` | flagB2c | 0 | 0 | 0x0e |
 *
 * 目标序列（以 0x0045AE80 为例）：
 *   56 8bf1 83be 280b0000 01 7427
 *   8b0d 889e5200 e8 795f0200
 *   8b4608 6a01 c786 280b0000 01000000 6a1c 8b08 50 ff91 e4000000
 *   5e c3 / 33c0 5e c3
 *
 * ★ 关键：`child` 必须写成 `child->doThing(...)`（不要先存局部 `Child45* c`），
 *   才会生成 eax=child、ecx=vtable、`push eax`、`call [ecx+0xe4]`；
 *   用局部指针会把 child 放 edx、vtable 放 eax，长度相同但寄存器不同。
 * ★ `if (flag != old) { helper(); flag = new; return child->doThing(...); } return 0;`
 *   才会把 `flag = new` 插在 push new 与 push 0x1c 之间（编译器调度）。
 *
 * `StateChild49` 的 vtable 第 57 槽（0xe4/4）是 `doThing`，它是 `__stdcall` 虚方法：
 * 因此 this 作为栈上第一个参数被 push，并由被调方清栈（本函数末尾无 add esp）。
 */

struct StateChild49 {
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
    virtual void m15();
    virtual void m16();
    virtual void m17();
    virtual void m18();
    virtual void m19();
    virtual void m20();
    virtual void m21();
    virtual void m22();
    virtual void m23();
    virtual void m24();
    virtual void m25();
    virtual void m26();
    virtual void m27();
    virtual void m28();
    virtual void m29();
    virtual void m30();
    virtual void m31();
    virtual void m32();
    virtual void m33();
    virtual void m34();
    virtual void m35();
    virtual void m36();
    virtual void m37();
    virtual void m38();
    virtual void m39();
    virtual void m40();
    virtual void m41();
    virtual void m42();
    virtual void m43();
    virtual void m44();
    virtual void m45();
    virtual void m46();
    virtual void m47();
    virtual void m48();
    virtual void m49();
    virtual void m50();
    virtual void m51();
    virtual void m52();
    virtual void m53();
    virtual void m54();
    virtual void m55();
    virtual void m56();
    virtual int __stdcall doThing(int a, int b);
};

struct StateGlobal49 {
    void helper();
};

extern StateGlobal49* g_state_global_529e88;

struct StateOwner49 {
    char unknown_0[8];
    StateChild49* child;
    char unknown_1[0xb1c];
    int flagB28;
    int flagB2c;
    int set1();
    int set0();
    int setE();
    int setF();
};
