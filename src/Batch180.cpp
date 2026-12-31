#include "Batch180.hpp"

// Batch180: 1 vtable slot target, v142 /MT /O2 /GS- /Oy-.

extern "C" volatile int g_4d10a0_180;
extern "C" void* g_4d7c24_180;
extern "C" void* g_529e88_180;
extern "C" int __fastcall call_417940_180(void* obj);
extern "C" void __stdcall call_48a540_180(int a, int b);

//@witness func=0x0040B0E0 kind=thiscall
int VtSlot180A::promote_tick() {
    if (!(flags & 2u)) return 0;
    int n = g_4d10a0_180 + 0x32;
    if (n > 999) { g_4d10a0_180 = 999; }
    else if (n < 0) { g_4d10a0_180 = 0; }
    else { if (n % 100 == 99) g_4d10a0_180 = n + 1; else g_4d10a0_180 = n; }
    char* esi = (char*)g_4d7c24_180;
    int ebx = g_529e88_mgr_180->find(*(int*)(esi + 0x54));
    if (!ebx) *(int*)(esi + 0x54) = ebx;
    int r = call_417940_180((void*)0x4d1004);
    *(float*)(ebx + 0x4b4) = (float)r / 100.0f;
    call_48a540_180(*(int*)(esi + 0x54), 2);
    flags &= ~2u;
    return 0;
}
