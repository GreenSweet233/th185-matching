#include "Batch94.hpp"

// ===========================================================================
// 弹出整数参数值（0x0048F100，183 字节，/O2）
// ===========================================================================
//@witness func=0x0048F100 kind=thiscall
int EclRunContext94::pop_int_arg_given_value(int index, int value) {
    EclRawInstr94* ins = current_instr();
    if (ins->variable_mask & (1 << index)) {
        if (value >= 0) {
            return *stack.local_ptr(value);
        }
        if (value <= -1 && value >= -100) {
            int old = stack.stack_offset;
            stack.stack_offset = old - 4;
            EclStackItem94 item = *(EclStackItem94*)((char*)stack.data + stack.stack_offset);
            stack.stack_offset = old - 8;
            char type = *((char*)stack.data + stack.stack_offset);
            int result;
            if (type == 'f') result = (int)item.f;
            else if (type == 'i') result = item.i;
            else result = item.i;
            return result;
        }
        return vm->get_int_global(value);
    }
    return value;
}
