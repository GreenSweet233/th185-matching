#include "Batch168.hpp"

// Batch168: 7 vtable slot targets, probed byte-exact under v142 /MT /O2 /GS- /Oy-.

extern "C" int* g_4d7c3c_168;
extern "C" int g_4d7afc_168;
extern "C" int g_4d1088_168;
extern "C" int g_4d7af8_168;
extern "C" void __stdcall call_40b430_168(int, int, int, int);

//@witness func=0x0044D7E0 kind=thiscall
int VtSlot168A::rewire() { p4->prev = p8; if (p8) p8->next = p4; return 0; }

//@witness func=0x0040D750 kind=thiscall
int VtSlot168C::set_4f() { float* p = (float*)g_4d7c3c_168; p[0x48288/4]=10.0f; p[0x4828c/4]=30.0f; p[0x48290/4]=110.0f; p[0x48294/4]=110.0f; return 0; }

//@witness func=0x004128E0 kind=thiscall
int VtSlot168D::m1() { if (g_4d7afc_168 >= 0xc8 && f58 < 0x64) { ++g_4d1088_168; ++f58; g_4d7afc_168 = 0; } return 0; }

//@witness func=0x00414E40 kind=thiscall
int VtSlot168D::m2() { if (flags & 2u) { g_4d1088_168 += 0x64; flags &= ~2u; } if (g_4d7af8_168 >= 0x14 && f58 < 0x64) { --g_4d1088_168; ++f58; g_4d7af8_168 = 0; } return 0; }

//@witness func=0x0040BBF0 kind=thiscall
int VtSlot168E::m(int a, int b) { int n = g_4d7c3c_168[0x47fcc/4] != 0 ? 0xd : 0xc; call_40b430_168(f58, a, b, n); return 0; }

//@witness func=0x0040CB20 kind=thiscall
int VtSlot168B::two_calls(int a, int b) { call_40b430_168(f58, a, b, 0x18); call_40b430_168(f5c, a, b, 0x19); return 0; }

//@witness func=0x0040CC60 kind=thiscall
int VtSlot168B::two_calls2(int a, int b) { call_40b430_168(f58, a, b, 0x1a); call_40b430_168(f5c, a, b, 0x1b); return 0; }
