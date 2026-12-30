#include "Batch171.hpp"

// Batch171: 3 vtable slot targets, v142 /MT /O2 /GS- /Oy-.

extern "C" void __cdecl opdel_48f711_171(void* p, unsigned int size);
extern "C" void __fastcall call_428700_171(void* p);
extern "C" int g_4d1074_171;
extern "C" int* g_4d7c3c_171;
extern "C" void __cdecl call_40ec30_171();
extern "C" void __fastcall call_463650_171(void* p);

//@witness func=0x004286D0+0x00428980 kind=thiscall
VtSlot171A* VtSlot171A::destroy(char flag) { call_428700_171(this); if (flag & 1) opdel_48f711_171(this, 0xa8); return this; }

//@witness func=0x0040EE20 kind=stdcall
int __stdcall check_threshold_171(int) { if (g_4d1074_171 >= 0x12c) { call_40ec30_171(); call_463650_171(g_4d7c3c_171); return 1; } return 0; }
