#include "Batch167.hpp"

// Batch167: 23 vtable slot targets, probed byte-exact under v142.

extern "C" int __stdcall call_40b1f0_167(int, int, int, int, int);
extern "C" void __stdcall call_48a650_167(int);
extern "C" int (__stdcall *g_4af08c_167)(int);
extern "C" void (__stdcall *g_4af0a4_167)(int, int, int, int);
extern "C" void __cdecl call_48f711_167(int, int);
extern "C" int* g_4d7c3c_167;
extern "C" int* g_4d7b08_167;

//@witness func=0x0040B550 kind=thiscall
int VtSlot167A::init_0x30_2() { field_58 = call_40b1f0_167(0, 48, 0, 48, 2); return 0; }
//@witness func=0x0040B660 kind=thiscall
int VtSlot167A::init_neg18_2() { field_58 = call_40b1f0_167(0, -24, 0, -24, 2); return 0; }
//@witness func=0x0040B770 kind=thiscall
int VtSlot167A::init_0x20_2() { field_58 = call_40b1f0_167(0, 32, 0, 32, 2); return 0; }
//@witness func=0x0040B880 kind=thiscall
int VtSlot167A::init_0x10_6() { field_58 = call_40b1f0_167(0, 16, 0, 16, 6); return 0; }
//@witness func=0x0040B990 kind=thiscall
int VtSlot167A::init_0x20_6a() { field_58 = call_40b1f0_167(0, 32, 0, 32, 6); return 0; }
//@witness func=0x0040BAA0 kind=thiscall
int VtSlot167A::init_0x20_6b() { field_58 = call_40b1f0_167(0, 32, 0, 32, 6); return 0; }
//@witness func=0x0040BCF0 kind=thiscall
int VtSlot167A::init_0x20_7() { field_58 = call_40b1f0_167(0, 32, 0, 32, 7); return 0; }
//@witness func=0x0040BE00 kind=thiscall
int VtSlot167A::init_0x1c_14() { field_58 = call_40b1f0_167(0, 28, 0, 28, 14); return 0; }
//@witness func=0x0040BF10 kind=thiscall
int VtSlot167A::init_neg14_14() { field_58 = call_40b1f0_167(0, -20, 0, -20, 14); return 0; }
//@witness func=0x0040C740 kind=thiscall
int VtSlot167A::init_0x24_18() { field_58 = call_40b1f0_167(0, 36, 0, 36, 18); return 0; }
//@witness func=0x0040C8C0 kind=thiscall
int VtSlot167A::init_neg3c_20() { field_58 = call_40b1f0_167(0, -60, 0, -60, 20); return 0; }
//@witness func=0x0040C9D0 kind=thiscall
int VtSlot167A::init_neg1e_44() { field_58 = call_40b1f0_167(0, -30, 0, -30, 68); return 0; }
//@witness func=0x0040CD60 kind=thiscall
int VtSlot167A::init_neg18_49() { field_58 = call_40b1f0_167(0, -24, 0, -24, 73); return 0; }
//@witness func=0x0040CE70 kind=thiscall
int VtSlot167A::init_neg30_4e() { field_58 = call_40b1f0_167(0, -48, 0, -48, 78); return 0; }
//@witness func=0x0040CF80 kind=thiscall
int VtSlot167A::init_0x16_50() { field_58 = call_40b1f0_167(0, 22, 0, 22, 80); return 0; }
//@witness func=0x0040D090 kind=thiscall
int VtSlot167A::init_neg280_4b() { field_58 = call_40b1f0_167(0, -640, 0, -640, 75); return 0; }

//@witness func=0x00410580 kind=thiscall
int VtSlot167B::reset(int) { field_58 = 0; call_48a650_167(field_1c); field_1c = 0; return 0; }

//@witness func=0x00410B30 kind=thiscall
int VtSlot167B::reset_2(int) { field_58 = 0; call_48a650_167(field_1c); field_1c = 0; return 0; }

//@witness func=0x004110D0 kind=thiscall
int VtSlot167B::reset_3(int) { field_58 = 0; call_48a650_167(field_1c); field_1c = 0; return 0; }

//@witness func=0x004719E0 kind=thiscall
void VtSlot167C::release() { if (field_4 != -1) { g_4af08c_167(field_4); field_4 = -1; field_8 = 0; } }

//@witness func=0x00471AD0 kind=thiscall
bool VtSlot167D::invoke(int a, int b) { if (field_4 == -1) return false; g_4af0a4_167(field_4, a, 0, b); return true; }

//@witness func=0x00471B80 kind=thiscall
VtSlot167E* VtSlot167E::construct(char a) { vptr = (void*)0x4bb1bc; if (a & 1) call_48f711_167((int)this, 4); return this; }

//@witness func=0x0040D7F0 kind=thiscall
int VtSlot167F::clear() { *(float*)((char*)g_4d7c3c_167 + 0x48298) = 224.0f; if (g_4d7b08_167) *(int*)((char*)g_4d7b08_167 + 0x29c) |= 0x4000; return 0; }

//@witness func=0x0040C020 kind=thiscall
int VtSlot167G::init_0x1c_17() { field_58 = call_40b1f0_167(0, 0x1c, 0, 0x1c, 0x17); *(int*)((char*)field_58 + 0xf8) = 0x463860; *(int*)(field_58 + 0xe0) = 2; return 0; }

//@witness func=0x0040C140 kind=thiscall
int VtSlot167G::init_0x1c_17b() { field_58 = call_40b1f0_167(0, 0x1c, 0, 0x1c, 0x17); *(int*)((char*)field_58 + 0xf8) = 0x4638c0; *(int*)(field_58 + 0xe0) = 2; return 0; }

//@witness func=0x0040D1A0 kind=thiscall
int VtSlot167G::init_neg3c_16() { field_58 = call_40b1f0_167(0, -0x3c, 0, -0x3c, 0x16); *(int*)((char*)field_58 + 0xf8) = 0x40d2d0; *(int*)((char*)field_58 + 0xe8) |= 2; return 0; }

//@witness func=0x004132B0 kind=thiscall
int VtSlot167G::init_neg28_52() { field_58 = call_40b1f0_167(0, -0x28, 0, -0x28, 0x52); *(int*)((char*)field_58 + 0xf8) = 0x413380; *(int*)((char*)field_58 + 0xe8) |= 2; return 0; }

//@witness func=0x0040BBB0 kind=thiscall
int VtSlot167G::init_0x10_7() { field_58 = call_40b1f0_167(0, 0x10, 0, 0x10, 7); *(int*)((char*)field_58 + 0xb8) = 0; *(int*)((char*)field_58 + 0xbc) = 0x41a00000; *(int*)((char*)field_58 + 0xf8) = 0x463790; return 0; }
