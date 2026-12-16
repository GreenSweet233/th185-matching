#pragma once

/**
 * 第 95 批：EclRunContext 包装器的 get_int_arg_given_value（0x00440100，172B，/O2）。
 * Wrapper (+0x5590) -> Inner (+0xc) -> EclRunContext；按给定 value 解析 ECL 整数参数。
 */

union EclStackItem95 {
    int i;
    float f;
};

struct EclStackEntry95 {
    char type;
    char unknown_1[3];
    EclStackItem95 value;
};

struct EclRawInstr95 {
    int time;
    unsigned short opcode;
    unsigned short total_size;
    unsigned short variable_mask;
    char rest[6];
    EclStackItem95 args[1];
};

struct SubEntry95 {
    int unknown;
    char* bytecode;
};

struct FileMgr95 {
    char unknown_0[0x10c];
    SubEntry95* subroutines;
};

struct VM95 {
    virtual void run_over_300();
    virtual int get_int_global(int value);
    char unknown_0[0x1218 - 4];
    FileMgr95* file_manager;
};

struct EclStack95 {
    EclStackItem95 data[0x400];
    int stack_offset;
    int base_offset;
    int* local_ptr(int offset) {
        return (int*)((char*)data + base_offset + offset);
    }
};

struct EclRunContext95 {
    char unknown_0[4];
    int sub_index;
    int offset;
    EclStack95 stack;
    char unknown_1[4];
    VM95* vm;
    EclRawInstr95* current_instr() {
        if (offset == -1 || sub_index == -1) return 0;
        return (EclRawInstr95*)(vm->file_manager->subroutines[sub_index].bytecode + 0x10 + offset);
    }
};

struct Inner95 {
    char unknown_0[0xc];
    EclRunContext95* ctx;
};

struct Wrapper95 {
    char unknown_0[0x5590];
    Inner95* inner;
    int get_int_arg_given_value(int index, int value);
};
