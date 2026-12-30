#pragma once

// Batch176: vtable slot target (.rdata vtable array, not a direct call target).
// 1 address, v142 /MT /O2 /GS- /Oy-.

struct VtSlot176A {
    char unknown_0[0x54];
    unsigned flags;
    int tick_gate();
};
