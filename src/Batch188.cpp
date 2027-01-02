#include "Batch188.hpp"

// Batch188: 1 call target, v142 /MT /O1 /GS- /Oy- /hotpatch /arch:IA32.

extern "C" void __cdecl release_49f051_188(void*);

//@witness func=0x004A48AC kind=cdecl
void check_header_188(void* p) {
    if (!p) return;
    p = (char*)p - 4;
    p = (char*)p - 4;
    if (*(int*)p == 0xdddd) release_49f051_188(p);
}
