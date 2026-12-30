#pragma once

// Batch169: vtable slot targets (.rdata vtable arrays, not direct call targets).
// 5 addresses: 0x00411390 group (4) under v143 /MT /O2 /GS- /Oy-, 0x00471A10 under v142.

struct VtSlot169A {
    char unknown_0[0x34];
    int field_34;
    int field_38;
    int field_3c;
    int field_40;
    unsigned field_44;
    char unknown_48[0xc];
    unsigned flags;
    int field_58;
    void reset_all();
};

struct VtSlot169B {
    int unknown_0;
    int field_4;
    unsigned field_8;
    int invoke(int a, int b);
};
