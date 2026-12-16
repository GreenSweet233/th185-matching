#include "Batch95.hpp"

// ===========================================================================
// 给定整数参数解析（0x00440100，172 字节，/O2）
// ===========================================================================
//@witness func=0x00440100 kind=thiscall
int Wrapper95::get_int_arg_given_value(int index, int value) {
    EclRunContext95* ctx = inner->ctx;
    EclRawInstr95* ins = ctx->current_instr();
    if (ins->variable_mask & (1 << index)) {
        if (value >= 0) return *ctx->stack.local_ptr(value);
        if (value >= -100) {
            EclStackEntry95* entry = (EclStackEntry95*)((char*)ctx->stack.data + ctx->stack.stack_offset) + value;
            EclStackItem95 item = entry->value;
            char type = entry->type;
            int result;
            if (type == 'f') result = (int)item.f;
            else if (type == 'i') result = item.i;
            else result = item.i;
            return result;
        }
        return ctx->vm->get_int_global(value);
    }
    return value;
}
