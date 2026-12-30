#include "Batch166.hpp"

// Batch166: 7 vtable slot targets, probed byte-exact under v142 /MT /O2 /GS- /Oy-.

extern "C" int g_4d1078_166;
extern "C" int g_4d107c_166;
extern "C" char g_4bb228_166[];
extern "C" int (__stdcall *g_4af088_166)(int, int);
extern "C" int (__stdcall *g_4af0a4_166)(int, int, int, int);
extern "C" void __fastcall f_437890_166(void* p);

//@witness func=0x0040E880 kind=thiscall
int VtSlot166A::store_global(int) { field_58 = g_4d1078_166; return 0; }

//@witness func=0x004115A0 kind=thiscall
unsigned VtSlot166B::combine() { return (field_58 << 16) | word_38; }

//@witness func=0x004737C0 kind=thiscall
void* VtSlot166C::get_or_default() { return field_4 ? field_4 : g_4bb228_166; }

//@witness func=0x00471AB0 kind=thiscall
int VtSlot166D::call_api() { if (field_4 == -1) return 0; return g_4af088_166(field_4, 0); }

//@witness func=0x00437880 kind=thiscall
void VtSlot166E::redirect() { f_437890_166((char*)this + 0x1230); }

//@witness func=0x00433950 kind=stdcall
float __stdcall zero_float_166(int) { return 0.0f; }

//@witness func=0x00471A90 kind=thiscall
int VtSlot166D::call_api2() { if (field_4 == -1) return 0; return g_4af0a4_166(field_4, 0, 0, 1); }
