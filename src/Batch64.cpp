#include "Batch64.hpp"

// ===========================================================================
// U26 setter + flag reset（0x0045E050）
// ===========================================================================
//@witness func=0x0045E050 kind=thiscall
int SetterResetProbe64::update(int v) {
    f1f4 = v;
    unsigned* flagSlot = &flags;
    unsigned cur = *flagSlot;
    if (!(cur & 1)) {
        f10 = 0;
        f18 = 0;
        *flagSlot = cur | 1;
    }
    f10 = 0;
    f14 = 0;
    fc = -1;
    return v;
}

// ===========================================================================
// U26 setter + flag reset（0x0046B940）
// ===========================================================================
//@witness func=0x0046B940 kind=thiscall
int SetterResetProbe64B::update(int v) {
    setter = v;
    unsigned* flagSlot = &flags;
    unsigned cur = *flagSlot;
    if (!(cur & 1)) {
        f10 = 0;
        f18 = 0;
        *flagSlot = cur | 1;
    }
    f10 = 0;
    f14 = 0;
    fc = -1;
    return v;
}

// ===========================================================================
// U26 setter + flag reset（0x0041C9D0）
// ===========================================================================
//@witness func=0x0041C9D0 kind=thiscall
int SetterResetProbe64C::update(int v) {
    setter = v;
    unsigned* flagSlot = &flags;
    unsigned cur = *flagSlot;
    if (!(cur & 1)) {
        f10 = 0;
        f18 = 0;
        *flagSlot = cur | 1;
    }
    f10 = 0;
    f14 = 0;
    fc = -1;
    return v;
}

// ===========================================================================
// U26 setter + flag reset（0x0041FAF0）
// ===========================================================================
//@witness func=0x0041FAF0 kind=thiscall
int SetterResetProbe64D::update(int v) {
    setter = v;
    unsigned* flagSlot = &flags;
    unsigned cur = *flagSlot;
    if (!(cur & 1)) {
        f10 = 0;
        f18 = 0;
        *flagSlot = cur | 1;
    }
    f10 = 0;
    f14 = 0;
    fc = -1;
    return v;
}

// ===========================================================================
// U26 setter + flag reset（0x00433C00）
// ===========================================================================
//@witness func=0x00433C00 kind=thiscall
int SetterResetProbe64E::update(int v) {
    setter = v;
    unsigned* flagSlot = &flags;
    unsigned cur = *flagSlot;
    if (!(cur & 1)) {
        f10 = 0;
        f18 = 0;
        *flagSlot = cur | 1;
    }
    f10 = 0;
    f14 = 0;
    fc = -1;
    return v;
}

// ===========================================================================
// U26 setter + flag reset（0x0044CDC0）
// ===========================================================================
//@witness func=0x0044CDC0 kind=thiscall
int SetterResetProbe64F::update(int v) {
    setter = v;
    unsigned* flagSlot = &flags;
    unsigned cur = *flagSlot;
    if (!(cur & 1)) {
        f10 = 0;
        f18 = 0;
        *flagSlot = cur | 1;
    }
    f10 = 0;
    f14 = 0;
    fc = -1;
    return v;
}

// ===========================================================================
// U26 setter + flag reset（0x0045D0F0）
// ===========================================================================
//@witness func=0x0045D0F0 kind=thiscall
int SetterResetProbe64G::update(int v) {
    setter = v;
    unsigned* flagSlot = &flags;
    unsigned cur = *flagSlot;
    if (!(cur & 1)) {
        f10 = 0;
        f18 = 0;
        *flagSlot = cur | 1;
    }
    f10 = 0;
    f14 = 0;
    fc = -1;
    return v;
}
