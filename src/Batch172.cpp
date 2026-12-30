#include "Batch172.hpp"

// Batch172: 1 vtable slot target, v143 /MT /O2 /GS- /Oy-.

//@witness func=0x004120B0 kind=thiscall
void VtSlot172A::reset_partial() { flags &= ~2u; unsigned v = field_44; if (!(v & 1u)) { v |= 1u; field_38 = 0; field_40 = 0; field_44 = v; } field_38 = 0; field_3c = 0; field_34 = 0xffffffff; }
