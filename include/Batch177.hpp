#pragma once

// Batch177: vtable slot targets (.rdata vtable arrays, not direct call targets).
// 4 addresses: 2 at v142, 2 at v143, /MT /O2 /GS- /Oy-.

struct VtSlot177A {
    char unknown_0[0x54];
    unsigned flags;
    int try_advance(int a);
    int advance_tick();
};

struct VtSlot177B {
    char unknown_0[0x1c];
    int field_1c;
    int field_20;
    int field_24;
    int field_28;
    int field_2c;
    unsigned field_30;
    int field_34;
    int field_38;
    int field_3c;
    int field_40;
    unsigned field_44;
    char unknown_48[0xc];
    unsigned flags;
    int field_58;
    int field_5c;
    int field_60;
    char unknown_64[0x10];
    int field_74;
    void reset_5c();
    void reset_1c();
};
