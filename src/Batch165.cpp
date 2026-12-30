#include "Batch165.hpp"

// Batch165: 15 vtable slot targets, probed byte-exact under v142 /MT /O2 /GS- /Oy-.

extern "C" int g_4d9a40_165;
extern "C" int g_4d1038_165;
extern "C" int g_4d10b0_165;
extern "C" volatile int g_4d1078_165, g_4d107c_165;
extern "C" int* g_4d7ae0_165;

//@witness func=0x004178E0 kind=thiscall
int VtSlot165A::get_38() { return field_38; }

//@witness func=0x004294C0 kind=cdecl
int VtSlot165B::get_one() { return 1; }

//@witness func=0x004178F0 kind=thiscall
unsigned VtSlot165C::bit5() { return (flags >> 5) & 1; }

//@witness func=0x00414E10 kind=thiscall
void VtSlot165C::set_bit1_clear_58() { flags |= 2u; field_58 = 0; }

//@witness func=0x004132A0 kind=thiscall
void VtSlot165C::clear_bit1_set_global() { flags &= ~2u; g_4d9a40_165 = 0; }

//@witness func=0x00412AB0 kind=thiscall
int VtSlot165C::clear_bit1_set_1038() { if ((flags & 2u) == 0) return 0; g_4d1038_165 = 7; flags &= ~2u; return 0; }

//@witness func=0x00412B60 kind=thiscall
int VtSlot165C::clear_bit1_set_1038_zero() { if ((flags & 2u) == 0) return 0; g_4d1038_165 = 0; flags &= ~2u; return 0; }

//@witness func=0x004136A0 kind=thiscall
int VtSlot165C::clear_bit1_set_10b0() { if ((flags & 2u) == 0) return 0; g_4d10b0_165 = 2; flags &= ~2u; return 0; }

//@witness func=0x0040E7C0 kind=thiscall
int VtSlot165C::add_190_funds() { if ((flags & 2u) == 0) return 0; int a = g_4d1078_165, b = g_4d107c_165; if (a < b) { int c = a + 0x190; a = (c > b) ? b : c; g_4d1078_165 = a; } flags &= ~2u; return 0; }

//@witness func=0x0040E860 kind=thiscall
int VtSlot165D::set_flag164() { if (g_4d7ae0_165) *(int*)((char*)g_4d7ae0_165 + 0x164) = 1; return 0; }

//@witness func=0x0040E720 kind=thiscall
int VtSlot165D::set_flag7c557c() { if ((flags & 2u) == 0) return 0; *(int*)((char*)g_4d7ae0_165 + 0x7c557c) = 1; flags &= ~2u; return 0; }

//@witness func=0x0040E940 kind=thiscall
int VtSlot165D::set_flag7c5574() { if (g_4d7ae0_165) *(int*)((char*)g_4d7ae0_165 + 0x7c5574) = 1; return 0; }

//@witness func=0x00414D00 kind=stdcall
int VtSlot165E::add_100_funds() { int a = g_4d1078_165, b = g_4d107c_165; if (a < b) { int c = a + 100; a = (c > b) ? b : c; g_4d1078_165 = a; } return 0; }

//@witness func=0x0044D780 kind=stdcall
void __stdcall VtSlot165F::noop_2(int) {}

//@witness func=0x0044D7A0 kind=stdcall
void __stdcall VtSlot165F::noop_4() {}

//@witness func=0x0044D810 kind=stdcall
int __stdcall VtSlot165F::noop_20(int,int,int,int) { return 0; }
