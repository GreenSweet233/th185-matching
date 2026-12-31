#pragma once

// Batch180: vtable slot target (.rdata vtable array, not a direct call target).
// 1 address, v142 /MT /O2 /GS- /Oy-.

struct Mgr180 { int find(int id); };
extern Mgr180* g_529e88_mgr_180;

struct VtSlot180A {
    char unknown_0[0x54];
    unsigned flags;
    int promote_tick();
};
