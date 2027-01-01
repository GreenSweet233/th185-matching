#pragma once

// Batch184: 79-byte scalar-deleting-destructor targets (2 vtable slot targets).
// v143 /MT /O2 /GS- /Oy-.

struct Batch184Node {
    Batch184Node* a;
    Batch184Node* b;
    Batch184Node* c;
};

struct VtSlot184A {
    char unknown_0[0x10];
    Batch184Node* field_10;
    Batch184Node* field_14;
    char unknown_18[0x44];
    VtSlot184A* destroy_f8(char flag);
    VtSlot184A* destroy_c8(char flag);
};
