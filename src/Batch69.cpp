#include "Batch69.hpp"

// ===========================================================================
// manager find + flags |= 2 + list walk（0x0048A7D0，49B，/O2）
// ===========================================================================
//@witness func=0x0048A7D0 kind=thiscall
void ClsProbe69A::disable() {
    EntryProbe69* e = g_529e88->find(key);
    if (!e) return;
    e->flags |= 2;
    for (NodeProbe69* n = e->list; n; ) {
        n = n->source->method()->next;
    }
}

// ===========================================================================
// manager find + flags &= ~2 + list walk（0x0048A810，49B，/O2）
// ===========================================================================
//@witness func=0x0048A810 kind=thiscall
void ClsProbe69B::disable() {
    EntryProbe69* e = g_529e88->find(key);
    if (!e) return;
    e->flags &= ~2;
    for (NodeProbe69* n = e->list; n; ) {
        n = n->source->method()->next;
    }
}
