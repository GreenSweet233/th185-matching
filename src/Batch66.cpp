#include "Batch66.hpp"

// 0x0046B8E0: previous=current; current=v; zero=0; 然后 flags reset
//@witness func=0x0046B8E0 kind=thiscall
int U26CopyProbe66::update(int v) {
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
