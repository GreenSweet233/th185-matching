#pragma once

// Batch172: vtable slot target (.rdata vtable array, not direct call target).
// 0x004120B0: 54 bytes, v143 /MT /O2 /GS- /Oy- (void return variant).

struct VtSlot172A {
    char unknown_0[0x34];
    int field_34;
    int field_38;
    int field_3c;
    int field_40;
    unsigned field_44;
    char unknown_48[0xc];
    unsigned flags;
    void reset_partial();
};
