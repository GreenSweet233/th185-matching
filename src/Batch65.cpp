#include "Batch65.hpp"

// 0x00417E30: previous=setter; setter=v; 然后 flags reset
//@witness func=0x00417E30 kind=thiscall
int U26CopyProbe65::update(int v) {
    previous = setter;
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

// 0x00421510: previous=current; current=v; zero=0; 然后 flags reset
//@witness func=0x00421510 kind=thiscall
int U26CopyProbe65B::update(int v) {
    previous = current;
    current = v;
    zero = 0;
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

// 0x004704D0: previous=current; current=v; zero=0; 然后 flags reset
//@witness func=0x004704D0 kind=thiscall
int U26CopyProbe65C::update(int v) {
    previous = current;
    current = v;
    zero = 0;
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
