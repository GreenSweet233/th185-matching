#pragma once

// Batch170: vtable slot targets (.rdata vtable arrays, not direct call targets).
// 10 addresses, all v142 /MT /O2 /GS- /Oy-.

struct VtSlot170A {
    void* vptr;
    VtSlot170A* destroy(char flag);
};

struct VtSlot170B {
    void* vptr;
    VtSlot170B* destroy(char flag);
};

struct Inner170C {
    void destroy();
};

struct VtSlot170C {
    void* vptr;
    char unknown_0[0xbf0];
    Inner170C inner;
    VtSlot170C* destroy(char flag);
};

struct VtSlot170D {
    void* vptr;
    int field_4;
    int field_8;
    VtSlot170D* destroy(char flag);
};

struct VtSlot170E {
    void* vptr;
    VtSlot170E* destroy(char flag);
};

struct Inner170F {
    int x;
    void destroy();
};

struct VtSlot170F {
    void* vptr;
    char unknown_0[0xbf4];
    Inner170F a;
    char unknown_1[0x608];
    Inner170F b;
    char unknown_2[0x608];
    Inner170F c;
    VtSlot170F* destroy(char flag);
};

struct VtSlot170G {
    void* vptr;
    char unknown_0[0xbf4];
    Inner170F a;
    char unknown_1[0x608];
    Inner170F b;
    VtSlot170G* destroy(char flag);
};

struct VtSlot170H {
    void* vptr;
    char unknown_0[0xc18];
    Inner170F a;
    char unknown_1[0x608];
    Inner170F b;
    VtSlot170H* destroy(char flag);
};

struct VtSlot170I {
    char unknown_0[0x58];
    int field_58;
    int init();
};
