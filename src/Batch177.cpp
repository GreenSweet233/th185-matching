#include "Batch177.hpp"

// Batch177: 4 vtable slot targets, v142 /MT /O2 /GS- /Oy- (A) and v143 /MT /O2 /GS- /Oy- (B).

extern "C" int* g_4d7c3c_177;
extern "C" int g_4d10bc_177, g_4d1074_177;
extern "C" int __stdcall call_417790_177(int);
extern "C" void __fastcall call_40acc0_177(void*);
extern "C" void __fastcall call_463650_177(void*);

//@witness func=0x0040AE70 kind=thiscall
int VtSlot177A::try_advance(int a) {
    int v = *(int*)((char*)g_4d7c3c_177 + 0x47fac);
    if (v != 2 && v != 4) return 0;
    if (g_4d10bc_177 <= 0) return 0;
    if (a != 0) return 0;
    int r = call_417790_177(0x21);
    if (r != 0 && g_4d1074_177 >= 0x12c) return 0;
    call_40acc0_177((void*)this);
    call_463650_177(g_4d7c3c_177);
    g_4d10bc_177--;
    return 1;
}

extern "C" int g_4d1068_177, g_4d106c_177, g_4d1070_177, g_4d1074_177b;
extern "C" int* g_4d7b08_177;
extern "C" void* g_4b5cf8_177[];

//@witness func=0x00412C10 kind=thiscall
int VtSlot177A::advance_tick() {
    if ((flags & 2u) == 0) return 0;
    int e = g_4d106c_177;
    int a = e + e * 2;
    g_4d1070_177 += a; g_4d1074_177b += a;
    int* p = g_4d7b08_177;
    if (p) {
        int* q = *(int**)((char*)p + 0x90);
        if (q) {
            int k = *(int*)((char*)q + 0x5e0);
            if (k) { void (__fastcall* fn)(void*, int) = (void (__fastcall*)(void*, int))g_4b5cf8_177[k]; fn(q, 2); }
            *(int*)((char*)q + 0x494) = 2;
        }
    }
    g_4d1068_177 = 0; g_4d106c_177 = 0;
    flags &= ~2u;
    return 0;
}

extern "C" void __stdcall call_48a650_177(int);

//@witness func=0x00412460 kind=thiscall
void VtSlot177B::reset_5c() {
    flags &= ~2u;
    int* p = &field_58; call_48a650_177(p[1]); p[1] = 0; p[0] = 0; p[2] = 0;
    unsigned w = field_44;
    if (!(w & 1u)) { w |= 1u; field_38 = 0; field_40 = 0; field_44 = w; }
    field_38 = 0; field_3c = 0; field_34 = -1;
}

//@witness func=0x00414570 kind=thiscall
void VtSlot177B::reset_1c() {
    flags &= ~2u;
    unsigned w = field_30;
    if (!(w & 1u)) { w |= 1u; field_24 = 0; field_2c = 0; field_30 = w; }
    field_24 = 0; field_28 = 0; field_20 = -1; field_58 = 0;
    int* p = &field_1c; call_48a650_177(p[0]); p[0] = 0;
    field_74 = 0;
}
