#pragma once

// Batch168: vtable slot targets (.rdata vtable arrays, not direct call targets).
// 7 addresses across 7 probe-verified shapes, v142 /MT /O2 /GS- /Oy-.

struct Node168 {
    int f0;
    Node168* next;
    Node168* prev;
};

struct VtSlot168A {
    int f0;
    Node168* p4;
    Node168* p8;
    int rewire();
};

struct VtSlot168B {
    char unknown_0[0x58];
    int f58;
    int f5c;
    int two_calls(int a, int b);
    int two_calls2(int a, int b);
};

struct VtSlot168C {
    char unknown_0[0x58];
    int f58;
    int set_4f();
};

struct VtSlot168D {
    char unknown_0[0x54];
    unsigned flags;
    int f58;
    int m1();
    int m2();
};

struct VtSlot168E {
    char unknown_0[0x58];
    int f58;
    int m(int a, int b);
};
