#pragma once

// Batch178: vtable slot targets (.rdata vtable arrays, not direct call targets).
// 2 addresses, v142 /MT /O2 /GS- /Oy-.

struct VtSlot178A {
    char unknown_0[0x1810];
    void* field_1810;
    void* field_1814;
    void* field_1818;
    int purge_lists();
};

struct VtSlot178B {
    char unknown_0[0x58];
    void* field_58;
    int maybe_mark(void* p);
};
