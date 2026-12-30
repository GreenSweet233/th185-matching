#pragma once

// Batch166: vtable slot targets (.rdata vtable arrays, not direct call targets).
// 7 addresses across 7 probe-verified shapes, all v142 /MT /O2 /GS- /Oy-.

struct VtSlot166A {
    char unknown_0[0x58];
    int field_58;
    int store_global(int);
};

struct VtSlot166B {
    char unknown_0[0x38];
    unsigned short word_38;
    char unknown_3a[0x1e];
    unsigned field_58;
    unsigned combine();
};

struct VtSlot166C {
    int field_0;
    void* field_4;
    void* get_or_default();
};

struct VtSlot166D {
    int field_0;
    int field_4;
    int call_api();
    int call_api2();
};

struct VtSlot166E {
    char unknown_0[0x1230];
    void redirect();
};
