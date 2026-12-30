#pragma once

// Batch179: vtable slot target (.rdata vtable array, not a direct call target).
// 1 address, v142 /MT /O2 /GS- /Oy-.

struct VtSlot179A {
    virtual int slot_0();
    virtual int slot_1();
    virtual int f08(void* p, int n);
    virtual int slot_3();
    virtual int f10();
    virtual int f14();
    virtual bool f18(int a, int b);
    int field_4;
    unsigned field_8;
    void* request(int a);
};
