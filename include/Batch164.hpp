#pragma once

// Batch164: vtable slot targets (.rdata vtable arrays, not direct call targets).
// 22 addresses across 6 probe-verified shapes, v142 /MT /O2 or /O1 /GS- /Oy-.

struct VtSlot164A {
    char unknown_0[0x54];
    int flags;
    int adjust_4d1088();
};

struct VtSlot164B {
    char unknown_0[0x54];
    unsigned flags;
    int bump_funds();
};

struct VtSlot164C {
    char unknown_0[0x54];
    int flags;
    int update_flag20();
};

struct VtSlot164D {
    char unknown_0[0x54];
    unsigned flags;
    int bump_counter();
};

struct VtSlot164E {
    char unknown_0[0x58];
    int field_58;
    int dispatch_0040b570(int a, int b);
    int dispatch_0040b680(int a, int b);
    int dispatch_0040b790(int a, int b);
    int dispatch_0040b8a0(int a, int b);
    int dispatch_0040b9b0(int a, int b);
    int dispatch_0040bac0(int a, int b);
    int dispatch_0040bd10(int a, int b);
    int dispatch_0040be20(int a, int b);
    int dispatch_0040bf30(int a, int b);
    int dispatch_0040c050(int a, int b);
    int dispatch_0040c170(int a, int b);
    int dispatch_0040c8e0(int a, int b);
    int dispatch_0040c9f0(int a, int b);
    int dispatch_0040cd80(int a, int b);
    int dispatch_0040ce90(int a, int b);
    int dispatch_0040cfa0(int a, int b);
    int dispatch_0040d0b0(int a, int b);
};
