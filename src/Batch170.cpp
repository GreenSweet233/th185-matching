#include "Batch170.hpp"

// Batch170: 10 vtable slot targets (destructor family + object init), v142 /MT /O2 /GS- /Oy-.

extern "C" void __cdecl opdel_48f711_170(void* p, unsigned int size);
extern "C" void __fastcall call_433980_170(void* p);
extern "C" void __fastcall call_4243e0_170(void* p);
extern "C" void (__stdcall *g_4af08c_170)(int);
extern "C" void __cdecl call_490e91_170(void* p);
extern "C" int __stdcall call_40b1f0_170(int, int, int, int, int);

//@witness func=0x0044D9B0 kind=thiscall
VtSlot170A* VtSlot170A::destroy(char flag) { vptr = (void*)0x4b930c; if (flag & 1) opdel_48f711_170(this, 0x798); return this; }

//@witness func=0x00433B10 kind=thiscall
VtSlot170B* VtSlot170B::destroy(char flag) { vptr = (void*)0x4b8f64; call_433980_170(this); if (flag & 1) opdel_48f711_170(this, 0x122c); return this; }

//@witness func=0x0044E510 kind=thiscall
VtSlot170C* VtSlot170C::destroy(char flag) { inner.destroy(); vptr = (void*)0x4b930c; if (flag & 1) opdel_48f711_170(this, 0x2204); return this; }

//@witness func=0x004717E0 kind=thiscall
VtSlot170D* VtSlot170D::destroy(char flag) { int cur = field_4; vptr = (void*)0x4bb194; if (cur != -1) { g_4af08c_170(cur); field_4 = -1; field_8 = 0; } vptr = (void*)0x4bb1bc; if (flag & 1) opdel_48f711_170(this, 0xc); return this; }

//@witness func=0x004736B0+0x00473720 kind=thiscall
VtSlot170E* VtSlot170E::destroy(char flag) { vptr = (void*)0x4af890; call_490e91_170((char*)this + 4); if (flag & 1) opdel_48f711_170(this, 0xc); return this; }

//@witness func=0x0044DC80 kind=thiscall
VtSlot170F* VtSlot170F::destroy(char flag) { c.destroy(); b.destroy(); a.destroy(); vptr = (void*)0x4b930c; if (flag & 1) opdel_48f711_170(this, 0x1e1c); return this; }

//@witness func=0x0044E550 kind=thiscall
VtSlot170G* VtSlot170G::destroy(char flag) { b.destroy(); a.destroy(); vptr = (void*)0x4b930c; if (flag & 1) opdel_48f711_170(this, 0x1854); return this; }

//@witness func=0x0044E4D0 kind=thiscall
VtSlot170H* VtSlot170H::destroy(char flag) { b.destroy(); a.destroy(); vptr = (void*)0x4b930c; if (flag & 1) opdel_48f711_170(this, 0x1834); return this; }

//@witness func=0x0040C260 kind=thiscall
int VtSlot170I::init() { field_58 = call_40b1f0_170(0, 0x1c, 0, 0x1c, 0x10); *(int*)((char*)field_58 + 0xf8) = 0x40c480; *(int*)((char*)field_58 + 0xe8) |= 2; return 0; }
