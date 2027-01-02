#include "Batch189.hpp"

// Batch189: 1 vtable slot target, v142 /MT /O2 /GS- /Oy-.

extern "C" int g_4d7b0c_189;
extern "C" int g_4d1070_189, g_4d1074_189;
extern "C" int* g_4d7b08_189;
extern "C" void* g_4b5cf8_189[];
extern "C" int __fastcall roll_402800_189(void*);

//@witness func=0x0040A9B0 kind=thiscall
int VtSlot189A::apply_roll() {
    if (g_4d7b0c_189 == 0) return 1;
    if ((flags & 2u) == 0) return 0;
    int r = roll_402800_189((void*)0x4d7aa8);
    unsigned c = 0x32;
    unsigned d = (unsigned)r % c;
    d += c;
    g_4d1070_189 += (int)d;
    g_4d1074_189 += (int)d;
    int* p = g_4d7b08_189;
    if (p) {
        int* q = *(int**)((char*)p + 0x90);
        if (q) {
            int k = *(int*)((char*)q + 0x5e0);
            if (k) {
                void (__fastcall* fn)(void*, int) = (void (__fastcall*)(void*, int))g_4b5cf8_189[k];
                fn(q, (int)c - 0x30);
            }
            *(int*)((char*)q + 0x494) = 2;
        }
    }
    flags &= ~2u;
    return 0;
}
