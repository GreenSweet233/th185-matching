#pragma once

/**
 * 第 112 批：v143（MSVC 14.44.35207）逐字节 MATCH 的 6 个函数（组 B）。
 * 依据 ledger/toolchain-version-conflict-proposal.md + AGENTS.md 附录 C 授权；
 * tools/check_bytes.py 的 COMPILER_OVERRIDES 只对这些地址选 v143。
 *
 * | 地址 | 长度 | 函数 |
 * |---|---:|---|
 * | 0x00401610 | 164 | UpdateFuncRegistry112::unregister（注销回调，遍历 on_tick/on_draw 链表） |
 * | 0x00468AF0 | 111 | ReplayManager112::free_chunks(stage) 释放 stage chunk 链表 |
 * | 0x00473810 | 126 | AnmManager112::release_textures() 释放 loaded_anms 的 texture |
 * | 0x0048F230 | 135 | EclRunContext112::get_float_arg_ptr(index) ECL 浮点参数指针 |
 * | 0x00401150 | 171 | register_on_tick_401150(f, priority) |
 * | 0x00401200 | 171 | register_on_draw_401200(f, priority) |
 *
 * 类型名加 112 后缀避免与 Batch94.hpp 的 EclRunContext94/VM94 等字段不同的同名类型冲突。
 */

struct UpdateFunc112;
struct UpdateFuncList112 {
    UpdateFunc112* entry;
    UpdateFuncList112* next;
    UpdateFuncList112* prev;
    UpdateFuncList112* unk_c;
};
struct UpdateFunc112 {
    int priority;
    unsigned int flags;
    void* function;
    void* on_registration;
    void* on_cleanup;
    UpdateFuncList112 list_node;
    void* arg;
    ~UpdateFunc112() {
        function = 0;
        on_registration = 0;
        on_cleanup = 0;
    }
};
struct UpdateFuncRegistry112 {
    UpdateFunc112 on_tick_head;
    UpdateFunc112 on_draw_head;
    UpdateFuncList112* iter_next;
    int is_cleaning_up;
    void unregister(UpdateFunc112* f);
};

struct ChunkNode112 { void* entry; ChunkNode112* next; ChunkNode112* prev; char unknown_0[4]; };
struct Chunk112 { char unknown_0[0x18a4]; ChunkNode112 node; };
struct StageChunks112 { ChunkNode112* next; char unknown_0[12]; };
struct ReplayManager112 { char unknown_0[0x48]; StageChunks112 chunks[9]; void free_chunks(int stage); };

struct ITexture112 { virtual unsigned long __stdcall QueryInterface(); virtual unsigned long __stdcall AddRef(); virtual unsigned long __stdcall Release(); };
struct D3DEntry112 { ITexture112* texture; char unknown_0[0x10]; unsigned int flags; };
struct AnmLoaded112 { char unknown_0[0x110]; int entry_count; char unknown_1[0x10]; D3DEntry112* d3d; };
struct AnmManager112 { char unknown_0[0x312072c]; AnmLoaded112* loaded_anms[0x3a]; void release_textures(); };
extern"C" AnmManager112* g_AnmManager112;

union EclStackItem112 { int i; float f; };
struct EclRawInstr112 { int time; unsigned short opcode; unsigned short total_size; unsigned short variable_mask; char rest[6]; EclStackItem112 args[1]; };
struct SubEntry112 { int unknown; char* bytecode; };
struct FileMgr112 { char unknown_0[0x10c]; SubEntry112* subroutines; };
struct VM112 { virtual void run_over_300(); virtual int get_int_global(int value); virtual int* get_int_global_ptr(int value); virtual float get_float_global(int value); virtual float* get_float_global_ptr(int value); char unknown_0[0x1218 - 4]; FileMgr112* file_manager; };
struct EclStack112 { EclStackItem112 data[0x400]; int stack_offset; int base_offset; float* local_ptr(int offset) { return (float*)((char*)data + base_offset + offset); } };
struct EclRunContext112 { char unknown_0[4]; int sub_index; int offset; EclStack112 stack; char unknown_1[4]; VM112* vm;
    EclRawInstr112* current_instr() { if (offset == -1 || sub_index == -1) return 0; return (EclRawInstr112*)(vm->file_manager->subroutines[sub_index].bytecode + 0x10 + offset); }
    float* get_float_arg_ptr(int index);
};
