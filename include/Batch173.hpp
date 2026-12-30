#pragma once

// Batch173: vtable slot targets (.rdata vtable arrays, not direct call targets).
// 1 address, v142 /MT /O1 /GS- /Oy-.

struct VtSlot173A {
    void* vptr;
    VtSlot173A* destroy(char flag);
};
