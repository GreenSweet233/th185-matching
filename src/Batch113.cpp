#include "Batch113.hpp"

//@witness func=0x004312A0 kind=thiscall
void DispatchModeThree112::apply() {
    int index = slot;
    if (index != 0) {
        DispatchFn113 handler = g_dispatch_table_4b5cf8[index];
        handler(this, 3);
    }
    state = 3;
    refresh();
}

//@witness func=0x004312D0 kind=thiscall
void DispatchModeTwo112::apply() {
    int index = slot;
    if (index != 0) {
        DispatchFn113 handler = g_dispatch_table_4b5cf8[index];
        handler(this, 2);
    }
    state = 2;
    refresh();
}

//@witness func=0x00448070 kind=thiscall
void DispatchModeFour112::apply() {
    int index = slot;
    if (index != 0) {
        DispatchFn113 handler = g_dispatch_table_4b5cf8[index];
        handler(this, 4);
    }
    state = 4;
    refresh();
}