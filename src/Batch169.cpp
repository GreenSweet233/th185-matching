#include "Batch169.hpp"

// Batch169: 5 vtable slot targets.
// 0x00411390 / 0x00412EF0 / 0x00413720 / 0x00413A30: v143 14.44.35207 /MT /O2 /GS- /Oy-.
// 0x00471A10: v142 /MT /O2 /GS- /Oy-.

extern "C" int (__stdcall *g_4af090_169)(int, int, int, int*, int);

//@witness func=0x00411390+0x00412EF0+0x00413720+0x00413A30 kind=thiscall
void VtSlot169A::reset_all() { flags &= ~2u; unsigned v = field_44; if (!(v & 1u)) { v |= 1u; field_38 = 0; field_40 = 0; field_44 = v; } field_38 = 0; field_3c = 0; field_34 = 0xffffffff; field_58 = 0; }

//@witness func=0x00471A10 kind=thiscall
int VtSlot169B::invoke(int a, int b) { int r = 0; if (field_8 != 0x80000000u) return 0; g_4af090_169(field_4, a, b, &r, 0); return r; }
