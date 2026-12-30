#pragma once

// Batch163: vtable slot targets (.rdata vtable arrays, not direct call targets).
// 13 standalone short shapes, 217 addresses, probed v142 /MT /O2 /GS- /Oy-.

// Shape A: mov eax,[ecx]; jmp dword ptr [eax+0x2c/0x50] (virtual call tail-jump thunk).
struct VtDispatch163 {
    virtual void vm00();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual void vm12();
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    char unknown_0[0x54];
    volatile int zero58;
    volatile int zero5c;

    void jump_2c();
    void jump_50();
    void clear_58();
    void clear_58_5c();
};

// Shape B: and/or dword [ecx+0x54], 2u / followed by zero store.
struct VtFlag163 {
    char unknown_0[0x54];
    unsigned flags;
    int next_58;

    void clear_bit1();
    void set_bit1();
    void clear_bit1_and_next();
};

// Shape C: empty member function (ret 0).
struct VtEmpty163 {
    void noop();
};

