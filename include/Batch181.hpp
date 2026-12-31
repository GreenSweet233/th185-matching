#pragma once

// Batch181: vtable slot targets (.rdata vtable arrays, not direct call targets).
// 4 addresses, v142 /MT /O2 /GS- /Oy-.

struct VtSlot181A {
    char unknown_0[0x54];
    float field_54;
    float field_58;
    float field_5c;
    char unknown_60[0xc];
    float field_6c;
    void add_scaled(float a, float* b);
};
