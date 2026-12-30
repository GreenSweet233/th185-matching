#pragma once

// Batch175: vtable slot targets (.rdata vtable arrays, not direct call targets).
// 2 addresses, v142 /MT /O2 /GS- /Oy-.

struct VtSlot175A {
    char unknown_0[0x54];
    unsigned flags;
    int field_58;
    int field_5c;
    int field_60;
    void reset_or_set();
    void reset_and();
};
