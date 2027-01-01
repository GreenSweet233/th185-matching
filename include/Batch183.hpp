#pragma once

// Batch183: 76-byte scalar-deleting-destructor family (57 vtable slot targets).
// v143 /MT /O2 /GS- /Oy-.

struct Batch183Node {
    Batch183Node* a;
    Batch183Node* b;
    Batch183Node* c;
};

struct VtSlot183A {
    char unknown_0[0x10];
    Batch183Node* field_10;
    Batch183Node* field_14;
    char unknown_18[0x44];

    VtSlot183A* destroy_58(char flag);
    VtSlot183A* destroy_5c(char flag);
    VtSlot183A* destroy_64(char flag);
    VtSlot183A* destroy_68(char flag);
    VtSlot183A* destroy_6c(char flag);
    VtSlot183A* destroy_70(char flag);
    VtSlot183A* destroy_78(char flag);
    VtSlot183A* destroy_7c(char flag);
};
