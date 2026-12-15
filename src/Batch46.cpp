#include "Batch46.hpp"

// ===========================================================================
// 1. 按位改写 flags 第 11 位（0x00431240，30 字节）
// ===========================================================================
//
// ```asm
// 558bec                push ebp / mov ebp,esp
// 8b4508                mov  eax, [ebp+8]      ; v
// c1e00b                shl  eax, 11
// 3381 44010000         xor  eax, [ecx+0x144]  ; flags
// 2500 080000           and  eax, 0x800
// 3181 44010000         xor  [ecx+0x144], eax
// 5d c20400             pop  ebp / ret 4
// ```
//
//@witness func=0x00431240 kind=thiscall
void BitFlagSlot::set(int v) {
    flags = (flags & ~0x800u) | ((v << 11) & 0x800u);
}

// ===========================================================================
// 2. 按 id 查敌人链表（0x00434020，56 字节）
// ===========================================================================
//
// ```asm
// 558bec                push ebp / mov ebp,esp
// 8b5508 33c9 85d2 7506 mov edx,[ebp+8] / xor ecx,ecx / test / jne search
// 33c0 5d c20400        xor eax,eax / pop ebp / ret 4
// search:
// a1 ... 8b80 384f0000  mov eax,[g_enemy_manager] / mov eax,[eax+0x4f38]
// 85c0 7411             test eax,eax / je done
// loop:
// 8b08                  mov ecx,[eax]           ; item
// 3991 3c680000         cmp [ecx+0x683c], edx   ; item->id
// 7407                  je  done
// 8b4004 85c0 75ef     mov eax,[eax+4] / test / jne loop
// done: 8bc1 5d c20400  mov eax,ecx / pop ebp / ret 4
// ```
//
//@witness func=0x00434020 kind=stdcall
EnemyItem* __stdcall EnemyLookupById::run(int id) {
    EnemyItem* result = 0;
    if (id == 0) return 0;
    EnemyNode* n = g_enemy_manager->head;
    while (n != 0) {
        result = n->item;
        if (result->id == id) return result;
        n = n->next;
    }
    return result;
}

// ===========================================================================
// 3. 两级表查找（0x0048F650，50 字节）
// ===========================================================================
//
// ```asm
// 56 8b7108             push esi / mov esi,[ecx+8]
// 83feff 7425           cmp esi,-1 / je ret0
// 8b5104 83faff 741d    mov edx,[ecx+4] / cmp edx,-1 / je ret0
// 8b81 18100000         mov eax,[ecx+0x1018]
// 8b80 18120000         mov eax,[eax+0x1218]
// 8b80 0c010000         mov eax,[eax+0x10c]
// 8b44d004              mov eax,[eax+edx*8+4]
// 83c010 03c6           add eax,0x10 / add eax,esi
// 5e c3                 pop esi / ret
// ret0: 33c0 5e c3      xor eax,eax / pop esi / ret
// ```
//
//@witness func=0x0048F650 kind=thiscall
char* SlotLookup::get() {
    if (f8 == -1) return 0;
    if (f4 == -1) return 0;
    SlotEntry* e = &t1->table->entries[f4];
    return reinterpret_cast<char*>(e->data) + 0x10 + f8;
}

// ===========================================================================
// 5. 按槽位取 id 再查链表（0x00429BA0，72 字节）
// ===========================================================================
//
// ```asm
// 558bec                push ebp / mov ebp,esp
// 8b4508 33c9 56        mov eax,[ebp+8] / xor ecx,ecx / push esi
// 8b35 ...              mov esi,[g_enemy_manager]
// 8b548648              mov edx,[esi+eax*4+0x48]   ; ids[idx]
// 85d2 7507             test edx,edx / jne search
// 33c0 5e 5d c20400     xor eax,eax / pop esi / pop ebp / ret 4
// search:
// 8b86 384f0000         mov eax,[esi+0x4f38]
// 85c0 7419             test eax,eax / je done
// nop ...
// loop:
// 8b08                  mov ecx,[eax]
// 3991 3c680000         cmp [ecx+0x683c], edx
// 7407                  je  done
// 8b4004 85c0 75ef     mov eax,[eax+4] / test / jne loop
// done: 8bc1 5e 5dc20400 mov eax,ecx / pop esi / pop ebp / ret 4
// ```
//
//@witness func=0x00429BA0 kind=stdcall
EnemyItem* __stdcall EnemyLookupByIndex::run(int idx) {
    EnemyItem* result = 0;
    int id = g_enemy_manager->ids[idx];
    if (id == 0) return 0;
    for (EnemyNode* n = g_enemy_manager->head; n != 0; n = n->next) {
        result = n->item;
        if (result->id == id) return result;
    }
    return result;
}

// ===========================================================================
// 6. 环形表写入（0x00402A00，65 字节）
// ===========================================================================
//
// ```asm
// 8b918c000000          mov edx,[ecx+0x8c]      ; counter
// 8b01                  mov eax,[ecx]           ; f0
// 8944910c              mov [ecx+edx*4+0xc],eax ; arr1[counter]
// 8b918c000000          mov edx,[ecx+0x8c]
// 8b4108                mov eax,[ecx+8]         ; f8
// 8944914c              mov [ecx+edx*4+0x4c],eax; arr2[counter]
// ba0f000000            mov edx,0xf
// ff818c000000          inc dword [ecx+0x8c]
// 8b818c000000          mov eax,[ecx+0x8c]
// 83f810                cmp eax,0x10
// c781 d4000000 00000000 mov dword [ecx+0xd4],0
// 0f4dc2                cmovge eax,edx
// 89818c000000          mov [ecx+0x8c],eax
// c3                    ret
// ```
//
//@witness func=0x00402A00 kind=thiscall
void RingPushSlot::push() {
    arr1[counter] = f0;
    arr2[counter] = f8;
    ++counter;
    flag = 0;
    if (counter >= 0x10) counter = 0xf;
}

// ===========================================================================
// 7. PE 节表查找（计数循环）（0x004AACC0，67 字节）
// ===========================================================================
//
// ```asm
// 558bec 8b4508 33d2 53 56 57  push ebp/mov ebp,esp/mov eax,[ebp+8]/xor edx,edx/push ebx,esi,edi
// 8b483c 03c8            mov ecx,[eax+0x3c] / add ecx,eax
// 0fb74114 0fb75906      movzx eax,word [ecx+0x14] / movzx ebx,word [ecx+6]
// 83c018 03c1            add eax,0x18 / add eax,ecx
// 85db 741b              test ebx,ebx / je ret0
// 8b7d0c                 mov edi,[ebp+0xc]        ; rva
// loop:
// 8b700c 3bfe 7209       mov esi,[eax+0xc] / cmp edi,esi / jb next
// 8b4808 03ce 3bf9 720a  mov ecx,[eax+8] / add ecx,esi / cmp edi,ecx / jb found
// next: 42 83c028 3bd3 72e8 inc edx / add eax,0x28 / cmp edx,ebx / jb loop
// ret0: 33c0 5f 5e 5b 5d c3 xor eax,eax / pops / ret
// ```
//
//@witness func=0x004AACC0 kind=free
PeSectionHdr* PeSectionFinder2::find(void* module, unsigned rva) {
    unsigned char* img = reinterpret_cast<unsigned char*>(module);
    PeNtHdr* nt = reinterpret_cast<PeNtHdr*>(img + *reinterpret_cast<unsigned*>(img + 0x3c));
    PeSectionHdr* sec = reinterpret_cast<PeSectionHdr*>(reinterpret_cast<unsigned char*>(nt) + 0x18 + nt->file.optSize);
    unsigned n = nt->file.sections;
    for (unsigned i = 0; i < n; ++i) {
        if (rva >= sec->virtualAddress && rva < sec->virtualAddress + sec->virtualSize) return sec;
        sec++;
    }
    return 0;
}
