#include "Batch175.hpp"

// Batch175: 2 vtable slot targets, v142 /MT /O2 /GS- /Oy-.

extern "C" void __stdcall call_48a650_175(int);

//@witness func=0x0040AC30 kind=thiscall
void VtSlot175A::reset_or_set() { flags |= 2u; int* p = &field_5c; call_48a650_175(*p); *p = 0; field_58 = 0; field_60 = 0; }

//@witness func=0x0040EC00 kind=thiscall
void VtSlot175A::reset_and() { flags &= ~2u; int* p = &field_5c; call_48a650_175(*p); *p = 0; field_58 = 0; field_60 = 0; }
