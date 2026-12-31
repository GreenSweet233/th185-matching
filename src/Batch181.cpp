#include "Batch181.hpp"

// Batch181: 4 vtable slot targets, v142 /MT /O2 /GS- /Oy- /Ob1.

namespace {
float* __fastcall sincos_4587b0_181(float* out, float ang, float rad) {
    out[0] = ang * rad;
    out[1] = ang * rad;
    return out;
}
}

//@witness func=0x0044D9F0+0x0044DCD0+0x0044DD40+0x0044DDA0 kind=thiscall
void VtSlot181A::add_scaled(float a, float* b) {
    sincos_4587b0_181(b, field_6c, a);
    volatile float* vb = b;
    vb[0] += field_54;
    b[1] += field_58;
    b[2] += field_5c;
}
