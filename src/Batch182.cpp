#include "Batch182.hpp"

// Batch182: 1 vtable slot target, v142 /MT /O2 /GS- /Oy-.

extern "C" void* __cdecl call_48f6e1_182(unsigned);
extern "C" void* __fastcall call_44da90_182(void*);
extern "C" void __cdecl call_492e00_182(void*, void*, unsigned);

//@witness func=0x0044DA50 kind=thiscall
void* VtSlot182A::construct() {
    void* p = call_48f6e1_182(0x1e1c);
    void* volatile q;
    q = p;
    void* r = call_44da90_182(p);
    call_492e00_182(r, this, 0x1e1c);
    return r;
}
