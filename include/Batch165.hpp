#pragma once

// Batch165: vtable slot targets (.rdata vtable arrays, not direct call targets).
// 15 addresses across 15 probe-verified shapes, all v142 /MT /O2 /GS- /Oy-.

struct VtSlot165A {
    char unknown_0[0x38];
    int field_38;
    int get_38();
};

struct VtSlot165B {
    int get_one();
};

struct VtSlot165C {
    char unknown_0[0x54];
    unsigned flags;
    int field_58;
    unsigned bit5();
    void set_bit1_clear_58();
    void clear_bit1_set_global();
    int clear_bit1_set_1038();
    int clear_bit1_set_1038_zero();
    int clear_bit1_set_10b0();
    int add_190_funds();
};

struct VtSlot165D {
    char unknown_0[0x54];
    unsigned flags;
    int field_58;
    int set_flag164();
    int set_flag7c557c();
    int set_flag7c5574();
};

struct VtSlot165E {
    int __stdcall add_100_funds();
};

struct VtSlot165F {
    void __stdcall noop_2(int);
    void __stdcall noop_4();
    int __stdcall noop_20(int,int,int,int);
};
