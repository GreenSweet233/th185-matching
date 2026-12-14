#include "Batch39.hpp"

// ===========================================================================
// 1. 虚调用累加（0x00408FE0，38 字节）
// ===========================================================================
//
// ```asm
// 56                    push esi
// 8b35 b87a4d00         mov  esi, [g_collect_holder]
// 57                    push edi
// 33ff                  xor  edi, edi
// 8b761c                mov  esi, [esi+0x1c]    ; head
// 85f6                  test esi, esi
// 7410                  je   done
// loop:
// 8b0e                  mov  ecx, [esi]         ; node->obj
// 8b11                  mov  edx, [ecx]         ; vtable
// ff5220                call dword [edx+0x20]
// 8b7604                mov  esi, [esi+4]       ; next
// 0bf8                  or   edi, eax
// 85f6                  test esi, esi
// 75f0                  jne  loop
// done:
// 8bc7 5f 5e c3         mov eax,edi / pop edi / pop esi / ret
// ```
//
//@witness func=0x00408FE0 kind=free
int CollectAll::run() {
    int result = 0;
    for (CollectNode* node = g_collect_holder->head; node != 0; node = node->next) {
        result |= node->obj->collect();
    }
    return result;
}

// ===========================================================================
// 2. 链表头插（0x0049089C，36 字节）
// ===========================================================================
//
// ```asm
// 558bec                push ebp / mov ebp,esp
// 8b4d0c                mov  ecx, [ebp+0xc]     ; key
// 56                    push esi
// 8b7508                mov  esi, [ebp+8]       ; node
// 890e                  mov  [esi], ecx
// e8 ...                call get_push_holder
// 8b4824                mov  ecx, [eax+0x24]    ; head
// 894e04                mov  [esi+4], ecx       ; node->next = head
// e8 ...                call get_push_holder
// 897024                mov  [eax+0x24], esi    ; head = node
// 8bc6                  mov  eax, esi           ; return node
// 5e 5d c3              pop esi / pop ebp / ret
// ```
//
//@witness func=0x0049089C kind=free
PushNode* ListPush::push_front(PushNode* node, int key) {
    node->key = key;
    node->next = get_push_holder()->head;
    get_push_holder()->head = node;
    return node;
}

// ===========================================================================
// 3. 清标志位后递归遍历（0x0048A880，34 字节）
// ===========================================================================
//
// 与 Batch38 的 `Markable::mark` 对称：`or dword [ecx+0x534],2` →
// `and dword [ecx+0x534],0xfffffffd`，其余（含自调用与链表遍历）逐字节同形。
//
//@witness func=0x0048A880 kind=thiscall
void Markable::unmark() {
    flags &= ~2u;
    for (MarkNode* node = head; node != 0; node = node->next) {
        node->obj->unmark();
    }
}

// ===========================================================================
// 4. 停止并释放线程对象（0x00449440，44 字节）
// ===========================================================================
//
// ```asm
// 56                    push esi
// 8b35 0c7b4d00         mov  esi, [g_thread]
// c705 203e5700 00000000 mov dword [g_573E20], 0
// 85f6                  test esi, esi
// 7415                  je   done
// 8bce                  mov  ecx, esi
// e8 ...                call ThreadObj::stop
// 68 d8000000           push 0xd8
// 56                    push esi
// e8 ...                call free2
// 83c408                add  esp, 8
// done:
// 5e c3                 pop esi / ret
// ```
//
// ★ 全局指针先拷进局部 `p`，编译器才会用 esi 跨调用保存（直接 `g_thread->`
//   会在调用后重新 `mov ecx,[g_thread]`，字节不同）。
//
//@witness func=0x00449440 kind=free
void ThreadCleanup::run() {
    ThreadObj* p = g_thread;
    g_573E20 = 0;
    if (p != 0) {
        p->stop();
        free2(p, 0xd8);
    }
}

// ===========================================================================
// 5. 固定 this 的三参调用（0x0045AE10，35 字节）
// ===========================================================================
//
// ```asm
// a1 e4544d00           mov  eax, [g_4D54E4]
// b9 a03e5700           mov  ecx, 0x573EA0      ; this
// c1e804                shr  eax, 4
// 68 70944b00           push 0x4B9470
// 83e001                and  eax, 1
// 6a00                  push 0
// 83c003                add  eax, 3
// 50                    push eax
// e8 ...                call method(3+bit, 0, ptr)
// 33c0 c3               xor eax,eax / ret
// ```
//
//@witness func=0x0045AE10 kind=free
int PlanSubmit::run() {
    g_plan_target.method(3 + ((g_4D54E4 >> 4) & 1), 0, reinterpret_cast<void*>(0x4b9470));
    return 0;
}
