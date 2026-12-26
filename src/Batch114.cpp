#include "Batch114.hpp"

// ===========================================================================
// RegistrySlot114::get（0x0048AE90，44 字节，/O2）
// ===========================================================================
// 目标: mov edi,[0x529e88]; mov ecx,edi; push [esi]; call 0x48a4a0;
//       test eax,eax; jne tail; mov [esi],eax; lea eax,[edi+0xe4];
//       pop edi; pop esi; mov ecx,eax; pop ebp; jmp 0x406220。
// 必须先把全局 manager 读进局部 m：否则 v142 会在 call 后重新加载全局
// 并且不用 edi 保存，长度从 44 变短/寄存器分配不同。
//@witness func=0x0048AE90 kind=thiscall
void* RegistrySlot114::get(int arg) {
    RegistryManager114* manager = g_529e88;
    RegistryNode114* node = manager->find(id);
    if (!node) {
        id = 0;
        node = &manager->default_node;
    }
    return node->insert(arg);
}

// ===========================================================================
// TimerByte114::tick（0x0049BA58，55 字节，/O2）
// ===========================================================================
// 目标: 64 位 current 自增（add/adc）；limit 非 0 且 current > limit 返回 0；
//       否则 int r = target->helper(); r == -1 返回 0；否则返回 r（char）。
// r 必须是 int 局部：直接 return helper() 会生成 setne al / cmov，寄存器不同。
//@witness func=0x0049BA58 kind=thiscall
char TimerByte114::tick() {
    current++;
    if (limit != 0 && current > limit) {
        return 0;
    }
    int r = target->helper();
    if (r == -1) {
        return 0;
    }
    return r;
}

// ===========================================================================
// TimerWord114::tick（0x0049BA8F，63 字节，/O2）
// ===========================================================================
// 目标: 与 0x49BA58 相同的 64 位自增 + 上限判断；调用返回 unsigned short，
//       movzx eax,ax; mov ecx,0xffff; cmp ax,cx; 等于 0xffff 归零。
//@witness func=0x0049BA8F kind=thiscall
unsigned short TimerWord114::tick() {
    current++;
    if (limit != 0 && current > limit) {
        return 0;
    }
    unsigned short r = target->helper();
    if (r == 0xffff) {
        return 0;
    }
    return r;
}

// ===========================================================================
// Holder114::init（0x004339C0，101 字节，/O2）
// ===========================================================================
// 目标: push esi; mov esi,ecx; lea ecx,[esi+0x10]; mov [esi],vtable;
//       call 0x433870(Owner105::reset); 再把 8 个 slot.value 逐个写 0;
//       mov eax,esi; pop esi; ret。
// 注意 Owner105::reset 已经清过 value，但目标在调用后仍显式写 0（调用不可见，
// 不消重）；顺序是 value 0..7 逐槽、步长 0x30。
//@witness func=0x004339C0 kind=thiscall
Holder114* Holder114::init() {
    vtbl = &g_vtbl_4b8f64;
    owner.reset();
    owner.slots[0].value = 0;
    owner.slots[1].value = 0;
    owner.slots[2].value = 0;
    owner.slots[3].value = 0;
    owner.slots[4].value = 0;
    owner.slots[5].value = 0;
    owner.slots[6].value = 0;
    owner.slots[7].value = 0;
    return this;
}
