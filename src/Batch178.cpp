#include "Batch178.hpp"

// Batch178: 2 vtable slot targets, v142 /MT /O2 /GS- /Oy-.

extern "C" void __cdecl call_48f711_178(void*, unsigned);
extern "C" void __cdecl call_49337f_178(void*);

//@witness func=0x00454E10 kind=thiscall
int VtSlot178A::purge_lists() {
    void* e = field_1818;
    while (e) { void* next = *(void**)e; call_48f711_178(e, 0x3c); e = next; }
    if (field_1814) { call_49337f_178(field_1814); field_1814 = 0; }
    if (field_1810) { call_49337f_178(field_1810); field_1810 = 0; }
    return 0;
}

extern "C" char* g_4d7c3c_178;
extern "C" int __fastcall call_402800_178(void* p);

//@witness func=0x0040D9C0 kind=thiscall
int VtSlot178B::maybe_mark(void* p) {
    char* o = g_4d7c3c_178;
    char* r = *(char**)(o + 0x48240);
    int v = *(int*)((char*)p + 0xac);
    int idx = v >> 8;
    int lo = (unsigned char)v;
    char* e = *(char**)(r + idx*4 + 0xe0);
    if (e[lo*0x5c + 0x21] == 7) {
        if ((call_402800_178((void*)0x4d7aa8) & 7) == 0) *(void**)((char*)p + 0xf8) = (void*)0x40da70;
    }
    return 0;
}
