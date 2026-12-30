#include "Batch164.hpp"

// Batch164: 22 vtable slot targets (probed byte-exact under v142).
// G4-clean witness declarations; magic constants come from binary immediates.


extern "C" int g_4d1088_164;
//@witness func=0x0040A550 kind=thiscall
int VtSlot164A::adjust_4d1088() { if ((flags & 2) != 0) { g_4d1088_164 += 0xf; flags &= ~2; } return 0; }

extern "C" volatile int g_4d1078_164, g_4d107c_164;
//@witness func=0x0040AAB0 kind=thiscall
int VtSlot164B::bump_funds() { if ((flags & 2u) != 0) { int a = g_4d1078_164, b = g_4d107c_164; if (a < b) { int c = a + 100; a = (c > b) ? b : c; g_4d1078_164 = a; } flags &= ~2u; } return 0; }

extern "C" void* g_4d7c3c_164;
//@witness func=0x0040AB40 kind=thiscall
int VtSlot164C::update_flag20() { void* p = g_4d7c3c_164; if (p) { int f = flags; if (((unsigned*)p)[0x4809c / 4] & 0x180) f |= 0x20; else f &= ~0x20; flags = f; } return 0; }

extern "C" int g_4d10bc_164, g_4d10c4_164, g_4d10c8_164; extern "C" volatile int g_4d10c0_164;
//@witness func=0x00412E30+0x00414D50 kind=thiscall
int VtSlot164D::bump_counter() { if ((flags & 2u) == 0) return 0; int c = g_4d10bc_164; int a = g_4d10c0_164; g_4d10c8_164 = 7; if (c >= 7) a = 0; ++c; g_4d10c0_164 = a; g_4d10bc_164 = c; if (c > 7) { g_4d10bc_164 = 7; g_4d10c0_164 = 0; } ++g_4d10c4_164; flags &= ~2u; return 0; }

extern "C" void __stdcall call_40b430_164(int, int, int, int);

// dispatch constant 0xa (0x0040B570)
//@witness func=0x0040B570 kind=thiscall
int VtSlot164E::dispatch_0040b570(int a, int b) { call_40b430_164(field_58, a, b, 0xa); return 0; }

// dispatch constant 0xb (0x0040B8A0)
//@witness func=0x0040B8A0 kind=thiscall
int VtSlot164E::dispatch_0040b8a0(int a, int b) { call_40b430_164(field_58, a, b, 0xb); return 0; }

// dispatch constant 0xe (0x0040BE20)
//@witness func=0x0040BE20 kind=thiscall
int VtSlot164E::dispatch_0040be20(int a, int b) { call_40b430_164(field_58, a, b, 0xe); return 0; }

// dispatch constant 0x10 (0x0040C8E0)
//@witness func=0x0040C8E0 kind=thiscall
int VtSlot164E::dispatch_0040c8e0(int a, int b) { call_40b430_164(field_58, a, b, 0x10); return 0; }

// dispatch constant 0x11 (0x0040C050)
//@witness func=0x0040C050 kind=thiscall
int VtSlot164E::dispatch_0040c050(int a, int b) { call_40b430_164(field_58, a, b, 0x11); return 0; }

// dispatch constant 0x11 (0x0040C170)
//@witness func=0x0040C170 kind=thiscall
int VtSlot164E::dispatch_0040c170(int a, int b) { call_40b430_164(field_58, a, b, 0x11); return 0; }

// dispatch constant 0x12 (0x0040B680)
//@witness func=0x0040B680 kind=thiscall
int VtSlot164E::dispatch_0040b680(int a, int b) { call_40b430_164(field_58, a, b, 0x12); return 0; }

// dispatch constant 0x13 (0x0040B9B0)
//@witness func=0x0040B9B0 kind=thiscall
int VtSlot164E::dispatch_0040b9b0(int a, int b) { call_40b430_164(field_58, a, b, 0x13); return 0; }

// dispatch constant 0x14 (0x0040BD10)
//@witness func=0x0040BD10 kind=thiscall
int VtSlot164E::dispatch_0040bd10(int a, int b) { call_40b430_164(field_58, a, b, 0x14); return 0; }

// dispatch constant 0x15 (0x0040BF30)
//@witness func=0x0040BF30 kind=thiscall
int VtSlot164E::dispatch_0040bf30(int a, int b) { call_40b430_164(field_58, a, b, 0x15); return 0; }

// dispatch constant 0x17 (0x0040C9F0)
//@witness func=0x0040C9F0 kind=thiscall
int VtSlot164E::dispatch_0040c9f0(int a, int b) { call_40b430_164(field_58, a, b, 0x17); return 0; }

// dispatch constant 0x1c (0x0040CD80)
//@witness func=0x0040CD80 kind=thiscall
int VtSlot164E::dispatch_0040cd80(int a, int b) { call_40b430_164(field_58, a, b, 0x1c); return 0; }

// dispatch constant 0x1d (0x0040D0B0)
//@witness func=0x0040D0B0 kind=thiscall
int VtSlot164E::dispatch_0040d0b0(int a, int b) { call_40b430_164(field_58, a, b, 0x1d); return 0; }

// dispatch constant 0x1e (0x0040CE90)
//@witness func=0x0040CE90 kind=thiscall
int VtSlot164E::dispatch_0040ce90(int a, int b) { call_40b430_164(field_58, a, b, 0x1e); return 0; }

// dispatch constant 0x1f (0x0040CFA0)
//@witness func=0x0040CFA0 kind=thiscall
int VtSlot164E::dispatch_0040cfa0(int a, int b) { call_40b430_164(field_58, a, b, 0x1f); return 0; }

// dispatch constant 0x20 (0x0040B790)
//@witness func=0x0040B790 kind=thiscall
int VtSlot164E::dispatch_0040b790(int a, int b) { call_40b430_164(field_58, a, b, 0x20); return 0; }

// dispatch constant 0x21 (0x0040BAC0)
//@witness func=0x0040BAC0 kind=thiscall
int VtSlot164E::dispatch_0040bac0(int a, int b) { call_40b430_164(field_58, a, b, 0x21); return 0; }
