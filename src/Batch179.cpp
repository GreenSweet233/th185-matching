#include "Batch179.hpp"

// Batch179: 1 vtable slot target, v142 /MT /O2 /GS- /Oy-.

extern "C" void* __cdecl call_493374_179(int n);
extern "C" void __cdecl call_49337f_179(void* p);

//@witness func=0x00471B00 kind=thiscall
void* VtSlot179A::request(int a) {
    if (field_8 != 0x80000000u) return 0;
    int n = f14();
    if ((unsigned)n > (unsigned)a) return 0;
    void* p = call_493374_179(n);
    if (!p) return 0;
    a = f10();
    if (!f18(a, 0)) return 0;
    if (!f08(p, n)) { call_49337f_179(p); return 0; }
    f18(a, 0);
    return p;
}
