#include "Batch176.hpp"

// Batch176: 1 vtable slot target, v142 /MT /O2 /GS- /Oy-.

extern "C" int g_4d7b0c_176, g_4d10bc_176, g_4d10c4_176, g_4d10c8_176;
extern "C" int g_4d10c0_176;

//@witness func=0x0040A330 kind=thiscall
int VtSlot176A::tick_gate() {
    if (g_4d7b0c_176 != 0 && (flags & 2u)) {
        g_4d10c8_176 = 7;
        if (g_4d10bc_176 >= 7) g_4d10c0_176 = 0;
        g_4d10bc_176++;
        if (g_4d10bc_176 > 7) { g_4d10bc_176 = 7; g_4d10c0_176 = 0; }
        g_4d10c4_176++;
        flags &= ~2u;
    }
    return 0;
}
