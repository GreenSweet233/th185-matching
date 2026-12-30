#include "Batch173.hpp"

// Batch173: 1 vtable slot target (cdecl callee pop ecx form), v142 /MT /O1 /GS- /Oy-.

extern "C" void __cdecl opdel_48f711_173(void* p, unsigned int size);
extern "C" void __cdecl call_490e91_173(void* p);

//@witness func=0x00491F25 kind=thiscall
VtSlot173A* VtSlot173A::destroy(char flag) { vptr = (void*)0x4af890; call_490e91_173((char*)this + 4); if (flag & 1) opdel_48f711_173(this, 0xc); return this; }
