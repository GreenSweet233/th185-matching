#include "Batch70.hpp"

// manager find + flags &= ~2 + list walk（0x00417B70，53B，/O2）
//@witness func=0x00417B70 kind=thiscall
void ClsProbe70::disable() {
    EntryProbe69* e = g_529e88->find(key);
    if (!e) return;
    e->flags &= ~2;
    for (NodeProbe69* n = e->list; n; ) {
        n = n->source->method()->next;
    }
}
