#pragma once

// Batch174: vtable slot targets (.rdata vtable arrays, not direct call targets).
// 2 addresses, v142 /MT /O2 /GS- /Oy-.

struct VtSlot174A {
    char unknown_0[0x7d0];
    unsigned field; 
    void toggle_low_bit(int a);
};

struct VtSlot174B {
    char unknown_0[0xc];
    unsigned field_0c;
    int adjust_flags(int a, int b);
};
