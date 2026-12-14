#include "Batch44.hpp"

// ===========================================================================
// 1. 尾部挂接节点（0x00417640，63 字节）
// ===========================================================================
//
// ```asm
// 558bec                  push ebp / mov ebp,esp
// 8b4104 85c0 740f        mov eax,[ecx+4] / test / je tail
// nop                     nop word [eax+eax]
// loop:
// 8bc8 8b4104 85c0 75f7   mov ecx,eax / mov eax,[ecx+4] / test / jne loop
// tail:
// 8b4104                  mov eax,[ecx+4]
// 8b5508                  mov edx,[ebp+8]        ; node
// 85c0 7409               test eax,eax / je skip
// 894204                  mov [edx+4],eax        ; node->next = eax
// 8b4104 895008           mov eax,[ecx+4] / mov [eax+8],edx
// skip:
// 83790c00                cmp dword [ecx+0xc],0
// 895104                  mov [ecx+4],edx
// 7403 89510c             je done / mov [ecx+0xc],edx
// done:
// 894a08                  mov [edx+8],ecx
// 5d c20400               pop ebp / ret 4
// ```
//
// ★ `this` 与节点同布局（+4 next / +8 prev / +0xc last），用 `reinterpret_cast<TreeLink*>(this)` 共用字段。
//
//@witness func=0x00417640 kind=thiscall
void TreeList::append(TreeLink* node) {
    TreeLink* cur = reinterpret_cast<TreeLink*>(this);
    while (cur->next != 0) cur = cur->next;
    if (cur->next != 0) {
        node->next = cur->next;
        cur->next->prev = node;
    }
    if (cur->last != 0) cur->last = node;
    cur->next = node;
    node->prev = cur;
}

// ===========================================================================
// 2. 条件释放 + 清字段 + 自旋等待（0x004243E0，82 字节）
// ===========================================================================
//
// ```asm
// 56 8bf1                 push esi / mov esi,ecx
// 8b86c8050000 85c0 7409  mov eax,[esi+0x5c8] / test / je
// 50 e8... 83c404         push eax / call release_field / add esp,4
// 83be b4050000 00        cmp dword [esi+0x5b4],0
// c786 c8050000 00000000  mov dword [esi+0x5c8],0
// c786 cc050000 00000000  mov dword [esi+0x5cc],0
// c786 44050000 00000000  mov dword [esi+0x544],0
// c7462c ffffffff         mov dword [esi+0x2c],-1
// 740c                    je done
// loop:
// c786 44050000 00000000  mov dword [esi+0x544],0
// ebf4                    jmp loop
// done: 5ec3              pop esi / ret
// ```
//
//@witness func=0x004243E0 kind=thiscall
void WaitCls::wait() {
    if (f5c8 != 0) {
        release_field(f5c8);
    }
    f5c8 = 0;
    f5cc = 0;
    f544 = 0;
    f2c = -1;
    while (f5b4 != 0) {
        f544 = 0;
    }
}

// ===========================================================================
// 3. 按 key 查链表（0x004342A0，43 字节）
// ===========================================================================
//
// ```asm
// 558bec                  push ebp / mov ebp,esp
// a1 1c7c4d00             mov eax,[g_find_holder]
// 8b4d08                  mov ecx,[ebp+8]        ; key
// 8b4014                  mov eax,[eax+0x14]     ; head
// 85c9 7413               test ecx,ecx / je ret0
// 85c0 740f               test eax,eax / je ret0
// loop:
// 3988 88000000           cmp [eax+0x88],ecx
// 7409                    je found
// 8b4008 85c0 75f1        mov eax,[eax+8] / test / jne loop
// ret0: 33c0              xor eax,eax
// found: 5d c20800        pop ebp / ret 8
// ```
//
//@witness func=0x004342A0 kind=stdcall
FindNode* __stdcall NodeFinder::run(int key, int unused) {
    FindNode* n = g_find_holder->head;
    if (key == 0) return 0;
    while (n != 0) {
        if (n->key == key) return n;
        n = n->next;
    }
    return 0;
}

// ===========================================================================
// 4. 虚调用释放三个全局对象（0x0045C8D0，89 字节）
// ===========================================================================
//
// ```asm
// 8b0d 6c544d00 85c9 7410   mov ecx,[g_vobj1] / test / je next
// 8b01 51 ff5008            mov eax,[ecx] / push ecx / call [eax+8]
// c705 6c544d00 00000000    mov [g_vobj1],0
// ... 对 g_vobj2 / g_vobj3 重复
// c705 6c544d00 00000000 c3 mov [g_vobj1],0 / ret   ; 末尾再清一次 g_vobj1
// ```
//
//@witness func=0x0045C8D0 kind=free
void VReleaser::run() {
    if (g_vobj1 != 0) { g_vobj1->release(g_vobj1); g_vobj1 = 0; }
    if (g_vobj2 != 0) { g_vobj2->release(g_vobj2); g_vobj2 = 0; }
    if (g_vobj3 != 0) { g_vobj3->release(g_vobj3); g_vobj3 = 0; }
    g_vobj1 = 0;
}

// ===========================================================================
// 5. 游标取字节（0x0049BACE，22 字节）
// ===========================================================================
//
// ```asm
// 8bd1                    mov edx,ecx
// 8b4a08                  mov ecx,[edx+8]        ; cur
// 3b4a04                  cmp ecx,[edx+4]        ; end
// 7504                    jne read
// 83c8ff c3               or eax,-1 / ret
// read:
// 0fb601 41               movzx eax,byte [ecx] / inc ecx
// 894a08 c3               mov [edx+8],ecx / ret
// ```
//
//@witness func=0x0049BACE kind=thiscall
int ByteStream::getByte() {
    if (cur == end) return -1;
    return *cur++;
}

// ===========================================================================
// 6. 读字符并置标志（0x0049CA8E，30 字节，/O1）
// ===========================================================================
//
// ```asm
// 8b5108 8a02             mov edx,[ecx+8] / mov al,[edx]
// 3c77 7508               cmp al,'w' / jne other
// 8d4201 894108 eb08      lea eax,[edx+1] / mov [ecx+8],eax / jmp set
// other:
// 3c43 7404 3c53 7504     cmp al,'C' / je / cmp al,'S' / jne done
// set: c6412401           mov byte [ecx+0x24],1
// done: c3                ret
// ```
//
//@witness func=0x0049CA8E kind=thiscall
void CharParser::scan() {
    char c = *ptr;
    if (c == 'w') {
        ptr++;
        flag = 1;
    } else if (c == 'C' || c == 'S') {
        flag = 1;
    }
}

// ===========================================================================
// 7. 阈值选择宽/窄字段（0x00492815，29 字节）
// ===========================================================================
//
// ```asm
// 558bec                  push ebp / mov ebp,esp
// 8b4510                  mov eax,[ebp+0x10]     ; lim
// 8b4d08                  mov ecx,[ebp+8]        ; o
// 817804 80000000         cmp dword [eax+4],0x80
// 7f06                    jg  wide
// 0fbe4108                movsx eax,byte [ecx+8]
// 5dc3                    pop ebp / ret
// wide: 8b4108 5dc3       mov eax,[ecx+8] / ret
// ```
//
//@witness func=0x00492815 kind=free
int LimitReader::run(WideValue* o, int unused, LimitBox* lim) {
    if (lim->limit <= 0x80) return reinterpret_cast<NarrowValue*>(o)->narrow;
    return o->wide;
}

// ===========================================================================
// 8. 条件清 flag + 三字段清零（0x004A2CA8，20 字节，/O1）
// ===========================================================================
//
// ```asm
// 33c0                    xor eax,eax
// 384114                  cmp byte [ecx+0x14],al
// 7403                    je skip
// 884114                  mov [ecx+0x14],al
// skip:
// 894108 89410c 894110    mov [ecx+8],eax / [ecx+0xc],eax / [ecx+0x10],eax
// c3                      ret
// ```
//
//@witness func=0x004A2CA8 kind=thiscall
void ClearSlot::clear() {
    if (flag) flag = 0;
    f8 = 0;
    fc = 0;
    f10 = 0;
}
