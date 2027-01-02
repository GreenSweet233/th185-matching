#include "Batch190.hpp"

// Batch190: 1 vtable slot target, v142 /MT /O2 /GS- /Oy-.

namespace {
struct P190 { char u[0x100]; void __thiscall stop(); };
struct S190 { char u[0xb0]; unsigned v; char w[0xd4 - 0xb4]; int d4; };
struct T190 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); char u[0x2c]; int f30; };
}  // namespace

extern "C" void* g_4d7b0c_190;
extern "C" P190* g_4d7c3c_190;
extern "C" T190* g_4d7adc_190;
extern "C" void __fastcall f_46a1b0_190(int);

//@witness func=0x00412D00 kind=cdecl
int run_190() {
    S190* s = (S190*)g_4d7b0c_190;
    if (s->v & 0x4000) return 0;
    g_4d7c3c_190->stop();
    T190* t = g_4d7adc_190;
    if (t->f30) t->v6();
    f_46a1b0_190(1);
    s->v |= 0x44000;
    *(volatile int*)&s->d4 = 0;
    return 0;
}
