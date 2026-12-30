#pragma once

// Batch167: vtable slot targets (.rdata vtable arrays, not direct call targets).
// 23 addresses across 6 probe-verified shapes, v142 /MT /O2 /GS- /Oy- or /O1.

struct VtSlot167A {
    char unknown_0[0x58];
    int field_58;
    int init_0x30_2();
    int init_neg18_2();
    int init_0x20_2();
    int init_0x10_6();
    int init_0x20_6a();
    int init_0x20_6b();
    int init_0x20_7();
    int init_0x1c_14();
    int init_neg14_14();
    int init_0x24_18();
    int init_neg3c_20();
    int init_neg1e_44();
    int init_neg18_49();
    int init_neg30_4e();
    int init_0x16_50();
    int init_neg280_4b();
};

struct VtSlot167B {
    char unknown_0[0x1c];
    volatile int field_1c;
    char unknown_20[0x38];
    volatile int field_58;
    int reset(int);
    int reset_2(int);
    int reset_3(int);
};

struct VtSlot167C {
    int field_0;
    int field_4;
    int field_8;
    void release();
};

struct VtSlot167D {
    int field_0;
    int field_4;
    bool invoke(int a, int b);
};

struct VtSlot167E {
    void* vptr;
    VtSlot167E* construct(char);
};

struct VtSlot167F {
    char unknown_0[0x54];
    unsigned flags;
    int field_58;
    int clear();
};

struct VtSlot167G {
    char unknown_0[0x58];
    int field_58;
    int init_0x1c_17();
    int init_0x1c_17b();
    int init_neg3c_16();
    int init_neg28_52();
    int init_0x10_7();
};
