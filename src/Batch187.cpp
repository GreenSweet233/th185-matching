#include "Batch187.hpp"

// Batch187: 1 vtable slot target, v142 /MT /O2 /GS- /Oy-.

extern "C" volatile int g_4d1078_187, g_4d107c_187;

//@witness func=0x0040E890 kind=thiscall
int VtSlot187A::step_down() {
    int v = f58;
    unsigned u = (unsigned)v;
    u -= 0x32u;
    v = (int)u;
    f58 = v;
    if (v < 0x64) { f58 = 0x64; v = 0x64; }
    int lim = g_4d107c_187;
    if (v > lim) { g_4d1078_187 = lim; return 0; }
    g_4d1078_187 = (v < 0) ? 0 : v;
    return 0;
}
