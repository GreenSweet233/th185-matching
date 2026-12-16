#pragma once

/**
 * 第 94 批：EclRunContext::pop_int_arg_given_value（0x0048F100，183B，/O2）。
 * 解析 ECL 指令的整数参数：局部偏移 / 弹出栈值 / VM 全局变量。
 */

union EclStackItem94 {
    int i;
    float f;
};

struct EclRawInstr94 {
    int time;
    unsigned short opcode;
    unsigned short total_size;
    unsigned short variable_mask;
    char rest[6];
    EclStackItem94 args[1];
};

struct SubEntry94 {
    int unknown;
    char* bytecode;
};

struct FileMgr94 {
    char unknown_0[0x10c];
    SubEntry94* subroutines;
};

struct VM94 {
    virtual void run_over_300();
    virtual int get_int_global(int value);
    char unknown_0[0x1218 - 4];
    FileMgr94* file_manager;
};

struct EclStack94 {
    EclStackItem94 data[0x400];
    int stack_offset;
    int base_offset;
    int* local_ptr(int offset) {
        return (int*)((char*)data + base_offset + offset);
    }
};

struct EclRunContext94 {
    char unknown_0[4];
    int sub_index;
    int offset;
    EclStack94 stack;
    char unknown_1[4];
    VM94* vm;

    EclRawInstr94* current_instr() {
        if (offset == -1 || sub_index == -1) return 0;
        return (EclRawInstr94*)(vm->file_manager->subroutines[sub_index].bytecode + 0x10 + offset);
    }
    int pop_int_arg_given_value(int index, int value);
};
