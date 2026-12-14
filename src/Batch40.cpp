#include "Batch40.hpp"

// ===========================================================================
// 1. 合并检查并更新（0x00409010，48 字节）
// ===========================================================================
//
// ```asm
// 558bec                push ebp / mov ebp,esp
// 56                    push esi
// ff7508                push dword [ebp+8]       ; value（arg2）
// 8bf1                  mov  esi, ecx
// ff767c                push dword [esi+0x7c]    ; field（arg1）
// e8 ...                call combine_values      ; __stdcall，调用后无清栈
// 85c0                  test eax, eax
// 7414                  je   fail
// 8bce                  mov  ecx, esi
// 89467c                mov  [esi+0x7c], eax
// e8 ...                call update              ; 成员调用 this=esi
// b801000000            mov  eax, 1
// 5e 5d c20400          pop esi / pop ebp / ret 4
// fail:
// 33c0 5e 5d c20400     xor eax,eax / pop esi / pop ebp / ret 4
// ```
//
//@witness func=0x00409010 kind=thiscall
int AddSlot::add(void* value) {
    int r = combine_values(field, value);
    if (r != 0) {
        field = reinterpret_cast<void*>(r);
        update();
        return 1;
    }
    return 0;
}

// ===========================================================================
// 2. 遍历链表并按条件虚调用（0x0044E720，55 字节）
// ===========================================================================
//
// ```asm
// 558bec                push ebp / mov ebp,esp
// 8b0d 1c7c4d00         mov  ecx, [g_list_holder]
// 8b4914                mov  ecx, [ecx+0x14]     ; head
// 85c9                  test ecx, ecx
// 741e                  je   done
// 56 57                 push esi / push edi
// 8b7d08                mov  edi, [ebp+8]       ; arg
// loop:
// 83791001              cmp  dword [ecx+0x10], 1
// 8b7108                mov  esi, [ecx+8]       ; next
// 7408                  je   skip
// 8b01                  mov  eax, [ecx]         ; vtable
// 6a00                  push 0
// 57                    push edi
// ff5028                call dword [eax+0x28]   ; method(arg, 0)，ecx=节点
// skip:
// 8bce                  mov  ecx, esi
// 85f6                  test esi, esi
// 75e9                  jne  loop
// 5f 5e                 pop edi / pop esi
// done:
// b801000000            mov  eax, 1
// 5d c20800             pop ebp / ret 8
// ```
//
//@witness func=0x0044E720 kind=stdcall
int __stdcall ListProcessor::process(void* arg, int unused) {
    VirtualListNode* node = g_list_holder->head;
    if (node == 0) return 1;
    while (node != 0) {
        VirtualListNode* next = node->next;
        if (node->flag != 1) {
            node->method(arg, 0);
        }
        node = next;
    }
    return 1;
}

// ===========================================================================
// 3. 查找后拷贝数据块（0x0048A8D0，48 字节）
// ===========================================================================
//
// ```asm
// 558bec                push ebp / mov ebp,esp
// ff31                  push dword [ecx]         ; id
// 8b0d 889e5200         mov  ecx, [g_data_manager]
// e8 ...                call find
// 85c0                  test eax, eax
// 7418                  je   done
// 8b4d08                mov  ecx, [ebp+8]       ; d
// f30f7e01              movq xmm0, qword [ecx]  ; 12 字节整体赋值
// 660fd680 f0050000     movq qword [eax+0x5f0], xmm0
// 8b4908                mov  ecx, [ecx+8]
// 8988 f8050000         mov  [eax+0x5f8], ecx
// done:
// 5d c20400             pop ebp / ret 4
// ```
//
//@witness func=0x0048A8D0 kind=thiscall
void DataSlot::apply(const DataRecord* d) {
    DataObj* o = g_data_manager->find(id);
    if (o != 0) {
        o->data = *d;
    }
}

// ===========================================================================
// 4. 按下标取目标并调度（0x0048A900，37 字节）
// ===========================================================================
//
// ```asm
// 558bec                push ebp / mov ebp,esp
// 8b511c                mov  edx, [ecx+0x1c]     ; index
// a1 889e5200           mov  eax, [g_dispatch_mgr]
// 8b8490 2c071203       mov  eax, [eax+edx*4+0x312072C]
// 85c0                  test eax, eax
// 740b                  je   done
// ff7508                push dword [ebp+8] ; arg（arg2）
// 51                    push ecx            ; this（arg1）
// 8bc8                  mov  ecx, eax        ; ecx=目标
// e8 ...                call DispatchEntry::method
// done:
// 5d c20400             pop ebp / ret 4
// ```
//
//@witness func=0x0048A900 kind=thiscall
void DispatchCaller::call(void* arg) {
    DispatchEntry* target = g_dispatch_mgr->table[index];
    if (target != 0) {
        target->method(this, arg);
    }
}

// ===========================================================================
// 5. 销毁：关句柄 + 释放自身（0x0048B2C0，51 字节）
// ===========================================================================
//
// ```asm
// 56                    push esi
// 8bf1                  mov  esi, ecx
// 837e7801              cmp  dword [esi+0x78], 1
// 7516                  jne  release
// ffb68c000000          push dword [esi+0x8c]
// ff15 8cf04a00         call dword [g_close_handle]  ; stdcall
// c7868c000000 ffffffff mov  dword [esi+0x8c], -1
// release:
// 68a0000000            push 0xa0
// 56                    push esi
// e8 ...                call free_object
// 83c408                add  esp, 8
// 8bc6                  mov  eax, esi
// 5e c20400             pop esi / ret 4
// ```
//
//@witness func=0x0048B2C0 kind=thiscall
void* Destroyable::destroy(unsigned flags) {
    if (state == 1) {
        g_close_handle(handle);
        handle = -1;
    }
    free_object(this, 0xa0);
    return this;
}
