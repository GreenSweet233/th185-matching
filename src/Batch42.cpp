#include "Batch42.hpp"

// ===========================================================================
// 1. 初始化流对象（0x00402CB0，61 字节）
// ===========================================================================
//
// ```asm
// 558bec 56 8bf1          push ebp / mov ebp,esp / push esi / mov esi,ecx
// e8 ...                  call base_init           ; thiscall
// 8b5508                  mov  edx, [ebp+8]
// 8d4608 50               lea  eax,[esi+8]; push eax   ; arg6 = &f8
// 6a00                    push 0
// ff750c                  push [ebp+0xc]          ; arg4 = b
// 895618                  mov  [esi+0x18], edx
// 52                      push edx                ; arg3 = a
// 6a00 6a00               push 0 / push 0
// c74610 01000000         mov  dword [esi+0x10], 1
// c7460c 00000000         mov  dword [esi+0xc], 0
// e8 ...                  call helper6
// 83c418                  add  esp, 0x18
// 894604                  mov  [esi+4], eax
// 5e 5d c20800            pop esi / pop ebp / ret 8
// ```
//
//@witness func=0x00402CB0 kind=thiscall
void StreamObj::init(void* a, void* b) {
    base_init();
    f_18 = a;
    f_10 = 1;
    f_c = 0;
    f4 = helper6(0, 0, a, b, 0, &f4 + 1);
}

// ===========================================================================
// 2. 收集 id（0x004090F0，70 字节）
// ===========================================================================
//
// ```asm
// 558bec 56               push ebp / mov ebp,esp / push esi
// 8b35 b87a4d00           mov  esi, [g_counter_holder]
// 8b761c                  mov  esi, [esi+0x1c]     ; head
// 85f6 7425               test esi,esi / je empty
// 57                      push edi
// 8b7d08                  mov  edi, [ebp+8]       ; out
// loop:
// 8b0e                    mov  ecx, [esi]
// 8b01                    mov  eax, [ecx]         ; vtable
// ff503c                  call dword [eax+0x3c]
// 8907                    mov  [edi], eax
// 8d7f04                  lea  edi, [edi+4]
// 8b7604 85f6 75ed        mov  esi,[esi+4] / test / jne loop
// c707 ffffffff           mov  dword [edi], -1
// 33c0 5f 5e 5d c20400    xor eax,eax / pops / ret 4
// empty:
// 8b4508 5e               mov  eax,[ebp+8] / pop esi
// c700 ffffffff           mov  dword [eax], -1
// 33c0 5d c20400          xor eax,eax / pop ebp / ret 4
// ```
//
//@witness func=0x004090F0 kind=stdcall
int __stdcall IdCollector::run(int* out) {
    CounterNode* n = g_counter_holder->head;
    if (n != 0) {
        do {
            *out++ = n->obj->getId();
            n = n->next;
        } while (n != 0);
    }
    *out = -1;
    return 0;
}

// ===========================================================================
// 3. 基类初始化并清两字段（0x00428410，48 字节）
// ===========================================================================
//
// ```asm
// 558bec 56               push ebp / mov ebp,esp / push esi
// ff750c                  push [ebp+0xc]          ; a（arg2）
// 8b7508                  mov  esi, [ebp+8]      ; o
// 56                      push esi               ; o（arg1）
// e8 ...                  call init_base          ; __stdcall
// 8bce                    mov  ecx, esi
// c786 c0050000 00000000  mov  dword [esi+0x5c0], 0
// c786 bc050000 00000000  mov  dword [esi+0x5bc], 0
// e8 ...                  call Obj::reset         ; thiscall
// 5e 5d c20800            pop esi / pop ebp / ret 8
// ```
//
//@witness func=0x00428410 kind=stdcall
void __stdcall InitHelper::run(InitObj* o, int a) {
    init_base(o, a);
    o->f5c0 = 0;
    o->f5bc = 0;
    o->reset();
}

// ===========================================================================
// 4. 构造式初始化 + float 8.0f（0x00429C10，30 字节）
// ===========================================================================
//
// ```asm
// 56                      push esi
// 68 80040000             push 0x480             ; arg3
// 8bf1                    mov  esi, ecx
// 6a00                    push 0                 ; arg2
// 56                      push esi               ; arg1 = this
// e8 ...                  call helper3           ; cdecl，ecx 仍为 this
// 83c40c                  add  esp, 0xc
// c7462c 00000041         mov  dword [esi+0x2c], 0x41000000  ; 8.0f
// 8bc6 5e c3              mov  eax, esi / pop esi / ret
// ```
//
//@witness func=0x00429C10 kind=thiscall
FloatInitObj* FloatInitObj::init() {
    helper3(this, 0, 0x480);
    f = 8.0f;
    return this;
}

// ===========================================================================
// 5. 释放两次并重置表（0x004315F0，64 字节）
// ===========================================================================
//
// ```asm
// 56 8b35 889e5200 57     push esi / mov esi,[g_reset_manager] / push edi
// 8bf9                    mov  edi, ecx
// 8bce                    mov  ecx, esi
// ffb6 4c071203           push [esi+0x312074c]   ; b
// e8 ...                  call release           ; thiscall(1 参)
// ffb6 48071203           push [esi+0x3120748]   ; a
// 8bce                    mov  ecx, esi
// e8 ...                  call release
// 8d87 40100000           lea  eax, [edi+0x1040]
// b9 00040000             mov  ecx, 0x400
// 5f 5e                   pop  edi / pop esi
// loop:
// c700 ffffffff           mov  dword [eax], -1
// 8d4020                  lea  eax, [eax+0x20]
// 83e901 75f2             sub  ecx,1 / jne loop
// c3                      ret
// ```
//
//@witness func=0x004315F0 kind=thiscall
void ResetTableOwner::reset() {
    ResetManager* m = g_reset_manager;
    m->release(m->b);
    m->release(m->a);
    for (int i = 0; i < 0x400; ++i) {
        table[i].first = -1;
    }
}

// ===========================================================================
// 6. 函数表调用 + 状态（0x004480D0，39 字节）
// ===========================================================================
//
// ```asm
// 56 8bf1                 push esi / mov esi, ecx
// 8b86 e0050000           mov  eax, [esi+0x5e0]   ; index
// 85c0 740e               test eax,eax / je skip
// 8b0485 f85c4b00         mov  eax, [eax*4+g_table]
// ba 05000000             mov  edx, 5
// ffd0                    call eax               ; __fastcall(this, 5)
// skip:
// c786 94040000 05000000  mov  dword [esi+0x494], 5
// 5e c3                   pop  esi / ret
// ```
//
//@witness func=0x004480D0 kind=thiscall
void TableCaller::f() {
    unsigned idx = index;
    if (idx != 0) {
        g_advance_table[idx](this, 5);
    }
    state = 5;
}

// ===========================================================================
// 7. 复制构造式初始化（0x004737D0，45 字节）
// ===========================================================================
//
// ```asm
// 558bec 56 8bf1          push ebp / mov ebp,esp / push esi / mov esi,ecx
// 0f57c0                  xorps xmm0, xmm0
// 8d4604 50               lea  eax,[esi+4]; push eax   ; arg2 = &pair
// c706 90f84a00           mov  dword [esi], vtable
// 660fd600                movq qword [eax], xmm0       ; pair() 零初始化
// 8b4508 83c004 50        mov  eax,[ebp+8]; add eax,4; push eax ; arg1=src->data
// e8 ...                  call copy_thing
// 83c408                  add  esp, 8
// 8bc6 5e 5d c20400       mov  eax,esi / pop esi / pop ebp / ret 4
// ```
//
// ★ 聚合成员在初始化列表写 `pair()` 才生成 `xorps + movq`；写 `pair{0,0}` 或逐个赋 0 都是两条 mov。
//
//@witness func=0x004737D0 kind=thiscall
CloneTarget::CloneTarget(const CloneSource* src) : pair() {
    copy_thing(src->data, &pair);
}

// ===========================================================================
// 8. 递归标记链表（0x0048A6B0，75 字节）
// ===========================================================================
//
// ```asm
// 558bec 56 8b7508 57     push ebp/mov ebp,esp/push esi/mov esi,[ebp+8]/push edi
// 8bf9                    mov  edi, ecx
// 85f6 7437               test esi,esi / je done
// 8b86 38050000           mov  eax, [esi+0x538]     ; flags
// a9 00000010             test eax, 0x10000000
// 752a                    jne  done
// 25 fffeffff             and  eax, 0xfffffeff
// 0d 80000000             or   eax, 0x80
// 8986 38050000           mov  [esi+0x538], eax
// 8bb6 98050000           mov  esi, [esi+0x598]     ; list
// 85f6 7410               test esi,esi / je done
// loop:
// ff36                    push dword [esi]          ; child
// 8bcf                    mov  ecx, edi
// e8 ...                  call mark
// 8b7604 85f6 75f0        mov  esi,[esi+4] / test / jne loop
// done:
// 5f 5e 5d c20400         pop edi / pop esi / pop ebp / ret 4
// ```
//
//@witness func=0x0048A6B0 kind=thiscall
void MarkOwner::mark(MarkTreeNode* node) {
    if (node == 0) return;
    if (node->flags & 0x10000000) return;
    node->flags = (node->flags & 0xfffffeff) | 0x80;
    for (MarkTreeNode* p = node->list; p != 0; p = p->next) {
        mark(p->child);
    }
}

// ===========================================================================
// 9. 解析游标取 int（0x00493FAD，43 字节）
// ===========================================================================
//
// ```asm
// 8079312a                cmp  byte [ecx+0x31], '*'
// 8d5124                  lea  edx, [ecx+0x24]      ; &value
// 7407                    je   cursor_path
// 52                      push edx
// e8 ...                  call parse_other         ; __stdcall，尾返回
// c3                      ret
// cursor_path:
// 83411404                add  dword [ecx+0x14], 4  ; cursor++
// 8b4114 8b40fc           mov  eax,[ecx+0x14]; mov eax,[eax-4]
// 8902                    mov  [edx], eax
// 85c0 7908               test eax,eax / jns done
// 83492004                or   dword [ecx+0x20], 4  ; flags |= 4
// f7d8                    neg  eax
// 8902                    mov  [edx], eax
// done:
// b001 c3                 mov  al,1 / ret
// ```
//
//@witness func=0x00493FAD kind=thiscall
bool TokenParser::parse() {
    if (mode != '*') {
        return parse_other(&value);
    }
    cursor++;
    value = cursor[-1];
    if (value < 0) {
        flags |= 4;
        value = -value;
    }
    return true;
}

// ===========================================================================
// 10. 累加两字段 + 管理器节点调度（0x0045DF60，74 字节）
// ===========================================================================
//
// ```asm
// 558bec                  push ebp / mov ebp,esp
// 8b4508                  mov  eax, [ebp+8]        ; v
// 01416c                  add  dword [ecx+0x6c], eax
// 014170                  add  dword [ecx+0x70], eax
// 56                      push esi
// 8b35 087b4d00           mov  esi, [g_advance_holder]
// 85f6 742e               test esi,esi / je done
// 8bb6 90000000           mov  esi, [esi+0x90]     ; node
// 85f6 7424               test esi,esi / je done
// 8b86 e0050000           mov  eax, [esi+0x5e0]    ; index
// 85c0 7410               test eax,eax / je skip
// 8b0485 f85c4b00         mov  eax, [eax*4+g_advance_table]
// ba 02000000             mov  edx, 2
// 8bce                    mov  ecx, esi
// ffd0                    call eax                ; __fastcall(node, 2)
// skip:
// c786 94040000 02000000  mov  dword [esi+0x494], 2
// done:
// 5e 5d c20400            pop esi / pop ebp / ret 4
// ```
//
//@witness func=0x0045DF60 kind=thiscall
void AdvanceCls::advance(int v) {
    a += v;
    b += v;
    if (g_advance_holder != 0) {
        AdvanceNode* n = g_advance_holder->node;
        if (n != 0) {
            if (n->index != 0) {
                g_advance_table[n->index](n, 2);
            }
            n->state = 2;
        }
    }
}
