#include "Batch112.hpp"

extern "C" void __cdecl operator_delete_48f711(void* pointer, unsigned int size);

//@witness func=0x00401610 kind=thiscall
void UpdateFuncRegistry112::unregister(UpdateFunc112* f) {
    if (f == 0) return;
    UpdateFuncList112* node = &on_tick_head.list_node;
    for (; node != 0; node = node->next) {
        if (node->entry == f) break;
    }
    if (node == 0) {
        node = &on_draw_head.list_node;
        for (; node != 0; node = node->next) {
            if (node->entry == f) break;
        }
        if (node == 0) return;
    }
    if (iter_next == node) iter_next = node->next;
    if (node->prev == 0) return;
    if (node->next != 0) node->next->prev = node->prev;
    if (node->prev != 0) node->prev->next = node->next;
    node->next = 0;
    node->prev = 0;
    f->function = 0;
    if (f->flags & 1) delete f;
}

//@witness func=0x00468AF0 kind=thiscall
void ReplayManager112::free_chunks(int stage) {
    ChunkNode112* node = chunks[stage].next;
    if (node == 0) return;
    for (; node != 0; ) {
        ChunkNode112* next = node->next;
        Chunk112* chunk = (Chunk112*)node->entry;
        if (chunk != 0) {
            if (chunk->node.next != 0) chunk->node.next->prev = chunk->node.prev;
            if (chunk->node.prev != 0) chunk->node.prev->next = chunk->node.next;
            chunk->node.next = 0;
            chunk->node.prev = 0;
            operator_delete_48f711(chunk, 0x18b4);
        }
        node = next;
    }
}

//@witness func=0x00473810 kind=thiscall
void AnmManager112::release_textures() {
    AnmLoaded112** anm = g_AnmManager112->loaded_anms;
    for (int i = 0; i < 0x3a; i++, anm++) {
        if (*anm == 0) continue;
        for (int j = 0; j < (*anm)->entry_count; j++) {
            if (((*anm)->d3d[j].flags & 1) && (*anm)->d3d[j].texture != 0) {
                (*anm)->d3d[j].texture->Release();
                (*anm)->d3d[j].texture = 0;
            }
        }
    }
}

//@witness func=0x0048F230 kind=thiscall
float* EclRunContext112::get_float_arg_ptr(int index) {
    EclRawInstr112* ins = current_instr();
    if (ins->variable_mask & (1 << index)) {
        float value = ins->args[index].f;
        if (value >= 0.0f) return stack.local_ptr((int)value);
        return vm->get_float_global_ptr((int)value);
    }
    return 0;
}

namespace {
struct Section189 { int unknown[6]; };
struct CriticalSections189 { Section189 cs[14]; unsigned char depth[14]; bool enabled; };
struct UpdateFunc189;
struct UpdateFuncList189 { UpdateFunc189* entry; UpdateFuncList189* next; UpdateFuncList189* prev; UpdateFuncList189* unk_c; };
struct UpdateFunc189 { int priority; unsigned int flags; void* function; void* on_registration; void* on_cleanup; UpdateFuncList189 list_node; void* arg; };
struct UpdateFuncRegistry189 { UpdateFunc189 on_tick_head; UpdateFunc189 on_draw_head; UpdateFuncList189* iter_next; int is_cleaning_up; };
}

extern "C" CriticalSections189 g_CriticalSections189;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection189(Section189* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection189(Section189* section);
extern "C" UpdateFuncRegistry189* g_UpdateFuncRegistry189;

//@witness func=0x00401150 kind=free
extern "C" int __stdcall register_on_tick_401150(UpdateFunc189* f, int priority) {
    UpdateFuncRegistry189* registry = g_UpdateFuncRegistry189;
    int result = 0;
    if (f->on_registration != 0) { result = ((int (__fastcall *)(void*))f->on_registration)(f->arg); f->on_registration = 0; }
    if (g_CriticalSections189.enabled) { EnterCriticalSection189(&g_CriticalSections189.cs[0]); g_CriticalSections189.depth[0]++; }
    f->priority = priority;
    UpdateFuncList189* node = &registry->on_tick_head.list_node;
    for (; node->next != 0 && node->next->entry->priority < priority; ) { node = node->next; }
    UpdateFuncList189* new_node = &f->list_node;
    if (node->next != 0) { new_node->next = node->next; node->next->prev = new_node; }
    if (node->unk_c != 0) { node->unk_c = new_node; }
    node->next = new_node; new_node->prev = node;
    if (g_CriticalSections189.enabled) { LeaveCriticalSection189(&g_CriticalSections189.cs[0]); g_CriticalSections189.depth[0]--; }
    return result;
}

//@witness func=0x00401200 kind=free
extern "C" int __stdcall register_on_draw_401200(UpdateFunc189* f, int priority) {
    UpdateFuncRegistry189* registry = g_UpdateFuncRegistry189;
    int result = 0;
    if (f->on_registration != 0) { result = ((int (__fastcall *)(void*))f->on_registration)(f->arg); f->on_registration = 0; }
    if (g_CriticalSections189.enabled) { EnterCriticalSection189(&g_CriticalSections189.cs[0]); g_CriticalSections189.depth[0]++; }
    f->priority = priority;
    UpdateFuncList189* node = &registry->on_draw_head.list_node;
    for (; node->next != 0 && node->next->entry->priority < priority; ) { node = node->next; }
    UpdateFuncList189* new_node = &f->list_node;
    if (node->next != 0) { new_node->next = node->next; node->next->prev = new_node; }
    if (node->unk_c != 0) { node->unk_c = new_node; }
    node->next = new_node; new_node->prev = node;
    if (g_CriticalSections189.enabled) { LeaveCriticalSection189(&g_CriticalSections189.cs[0]); g_CriticalSections189.depth[0]--; }
    return result;
}
