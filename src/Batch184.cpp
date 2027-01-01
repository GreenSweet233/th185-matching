#include "Batch184.hpp"

// Batch184: 2 vtable slot targets (79B scalar-deleting destructors), v143 /MT /O2 /GS- /Oy-.

extern "C" void __cdecl opdel_48f711_184(void* p, unsigned int size);

//@witness func=0x0040E690 kind=thiscall
VtSlot184A* VtSlot184A::destroy_f8(char flag) {
    *(void* volatile*)this = (void*)0x4b8998;
    Batch184Node* a = *(Batch184Node* volatile*)&field_10;
    if (a) a->c = field_14;
    if (field_14) field_14->b = field_10;
    field_10 = 0;
    field_14 = 0;
    if (flag & 1) opdel_48f711_184(this, 0xf8);
    return this;
}

//@witness func=0x0040F6E0 kind=thiscall
VtSlot184A* VtSlot184A::destroy_c8(char flag) {
    *(void* volatile*)this = (void*)0x4b8998;
    Batch184Node* a = *(Batch184Node* volatile*)&field_10;
    if (a) a->c = field_14;
    if (field_14) field_14->b = field_10;
    field_10 = 0;
    field_14 = 0;
    if (flag & 1) opdel_48f711_184(this, 0xc8);
    return this;
}
