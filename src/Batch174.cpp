#include "Batch174.hpp"

// Batch174: 2 vtable slot targets, v142 /MT /O2 /GS- /Oy-.

//@witness func=0x0044DE00 kind=thiscall
void VtSlot174A::toggle_low_bit(int a) { field ^= (field ^ a) & 1u; }

//@witness func=0x00458700 kind=thiscall
int VtSlot174B::adjust_flags(int a, int b) { if (b == 0) { field_0c &= ~4u; field_0c |= 2u; } return 0; }
