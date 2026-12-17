#include "Batch111.hpp"

extern"C" CriticalSections111 g_CriticalSections111;
extern"C" __declspec(dllimport) void __stdcall EnterCriticalSection111(Section111* section);
extern"C" __declspec(dllimport) void __stdcall LeaveCriticalSection111(Section111* section);

//@witness func=0x00404CE0 kind=thiscall
void ListNode111::unlink() { if (next) next->prev = prev; if (prev) prev->next = next; next = 0; prev = 0; }

//@witness func=0x0045DE30 kind=thiscall
int IntervalCls111::method(int delta) { if (field74 <= 0) return 0; field74 -= delta; if (field74 < 0) field74 = field7c; int a = (field74 + delta) / field7c; int b = field74 / field7c; return a != b; }

//@witness func=0x0045DE80 kind=thiscall
void CounterCls111::advance() { if (cur>=limit) zeroed=0; ++counter; ++cur; if (cur>limit) { cur=limit; zeroed=0; } }

//@witness func=0x00470FD0 kind=free
char* __fastcall skip_line(char* p, int* remaining) {
    for (; *p != '\n' && *p != '\r'; ) { if (*remaining == 0) break; p++; (*remaining)--; }
    if (*remaining == 0) return p;
    for (; *p == '\n' || *p == '\r'; ) { if (*remaining == 0) return p; p++; (*remaining)--; }
    return p;
}

//@witness func=0x00402790 kind=thiscall
unsigned short Rng::rand_u16() {
    if (g_CriticalSections111.enabled) { EnterCriticalSection111(&g_CriticalSections111.cs[10]); g_CriticalSections111.depth[10]++; }
    generation_count++;
    unsigned short a = (seed ^ 0x9630) - 0x6553;
    seed = (((a & 0xc000) >> 14) + (unsigned int)a * 4) & 0xffff;
    if (g_CriticalSections111.enabled) { LeaveCriticalSection111(&g_CriticalSections111.cs[10]); g_CriticalSections111.depth[10]--; }
    return seed;
}
