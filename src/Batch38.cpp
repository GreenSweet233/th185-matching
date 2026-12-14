#include "Batch38.hpp"

extern "C" long __cdecl _InterlockedExchange(long volatile*, long);

// ===========================================================================
// 1. 随机数 × 缩放（0x00405910，27 字节）
// ===========================================================================
//
// ```asm
// 558bec                push ebp / mov ebp,esp
// 51                    push ecx
// e8 ...                call roll_uniform      ; x87 返回 st(0)
// d80d 1cc84b00         fmul dword [0x4BC81C]
// d95dfc                fstp dword [ebp-4]
// f30f1045fc            movss xmm0, [ebp-4]   ; 返回走 xmm0
// 8be5 5d c3            mov esp,ebp / pop ebp / ret
// ```
//
// ★ 返回类型是 `float __vectorcall`（x86 上 float 返回值走 xmm0 的唯一途径）。
//
//@witness func=0x00405910 kind=free
float __vectorcall roll_scaled() {
    return roll_uniform() * g_roll_scale;
}

// ===========================================================================
// 2. 释放句柄槽（0x0048A790，24 字节）
// ===========================================================================
//
// ```asm
// 56                    push esi
// 8bf1                  mov  esi, ecx
// 8b0d 889e5200         mov  ecx, [g_manager]
// ff36                  push dword [esi]         ; value
// e8 ...                call Manager::release
// 85c0                  test eax, eax
// 7502                  jne  done
// 8906                  mov  [esi], eax          ; value = 0
// 5e c3                 pop esi / ret
// ```
//
//@witness func=0x0048A790 kind=thiscall
void HandleSlot::release() {
    extern Manager* g_manager;
    if (g_manager->release(value) == 0) {
        value = 0;
    }
}

// ===========================================================================
// 3. 递归标记链表（0x0048A850，34 字节）
// ===========================================================================
//
// ```asm
// 8389 34050000 02      or   dword [ecx+0x534], 2
// 56                    push esi
// 8bb1 98050000         mov  esi, [ecx+0x598]     ; head
// 85f6                  test esi, esi
// 740e                  je   done
// loop:
// 8b0e                  mov  ecx, [esi]           ; node->obj
// e8 ...                call mark                ; 自调用（重定位）
// 8b7604                mov  esi, [esi+4]        ; node->next
// 85f6                  test esi, esi
// 75f2                  jne  loop
// done:
// 5ec3                  pop esi / ret
// ```
//
// ★ 链表节点 `{ obj, next }` 与根对象不是同一个类型：根对象在 +0x598 存 head。
//
//@witness func=0x0048A850 kind=thiscall
void Markable::mark() {
    flags |= 2;
    for (MarkNode* node = head; node != 0; node = node->next) {
        node->obj->mark();
    }
}

// ===========================================================================
// 4. 空闲时原子清零（0x0048F8E9，29 字节）
// ===========================================================================
//
// ```asm
// 558bec                push ebp / mov ebp,esp
// e8 ...                call is_idle
// 85c0                  test eax, eax
// 740f                  je   done
// 807d0800              cmp  byte [ebp+8], 0
// 7509                  jne  done
// 33c0                  xor  eax, eax
// b9 846f4d00           mov  ecx, 0x4D6F84
// 8701                  xchg dword [ecx], eax
// done:
// 5dc3                  pop ebp / ret
// ```
//
// ★ `xchg [mem], reg` 不是普通赋值（普通赋值是 `c705`）—— 来自 `_InterlockedExchange`。
//
//@witness func=0x0048F8E9 kind=free
void clear_flag_if_idle(bool flag) {
    if (is_idle() != 0 && !flag) {
        _InterlockedExchange(&g_idle_flag, 0);
    }
}

// ===========================================================================
// 5. 常量参数 stdcall 转发（0x0048FD03，12 字节，/Os）
// ===========================================================================
//
// ```asm
// 558bec                push ebp / mov ebp,esp
// 6a08                  push 8
// e8 ...                call call_stdcall_int  ; 被调方自己清栈（无 pop ecx）
// 5dc3                  pop ebp / ret
// ```
//
// ★ 返回 int（返回值被返回）→ 编译器不做尾调用；/O2 会变 `jmp`，/Os 才保留 `call`。
//
//@witness func=0x0048FD03 kind=free
int call_with_eight() {
    return call_stdcall_int(8);
}

// ===========================================================================
// 6. 指针对转发（0x0048FDDE，14 字节，/Os）
// ===========================================================================
//
// ```asm
// 558bec                push ebp / mov ebp,esp
// ff7508                push dword [ebp+8]
// e8 ...                call call_cdecl_ptr
// 59                    pop  ecx
// 5dc3                  pop ebp / ret
// ```
//
//@witness func=0x0048FDDE kind=free
int forward_pointer(void* p) {
    return call_cdecl_ptr(p);
}

// ===========================================================================
// 7. 条件释放 + 清字段（0x00490E91，31 字节，/O1）
// ===========================================================================
//
// ```asm
// 558bec                push ebp / mov ebp,esp
// 56                    push esi
// 8b7508                mov  esi, [ebp+8]     ; slot（注意：不是 ecx！自由函数）
// 807e0400              cmp  byte [esi+4], 0
// 7408                  je   zero
// ff36                  push dword [esi]
// e8 ...                call release_int
// 59                    pop  ecx
// zero:
// 832600                and  dword [esi], 0
// c6460400              mov  byte [esi+4], 0
// 5e 5d c3              pop esi / pop ebp / ret
// ```
//
// ★ static 成员：签名含 `::` → check_bytes 走成员路径把 hpp 的类型一并带入；
//   自由函数 + 匿名 namespace 类型会被 MSVC 丢弃 .text（见 Batch35 的踩坑记录）。
//@witness func=0x00490E91 kind=free
void OwnedSlot::release_slot(OwnedSlot* slot) {
    if (slot->owned != 0) {
        release_int(slot->pointer);
    }
    slot->pointer = 0;
    slot->owned = 0;
}

// ===========================================================================
// 8. 两段式布尔校验（0x0049117E，31 字节，/O1）
// ===========================================================================
//
// ```asm
// e8 ...                call check_first
// 84c0                  test al, al
// 7503                  jne  second
// 32c0 c3               xor al,al / ret
// second:
// e8 ...                call check_second
// 84c0                  test al, al
// 7507                  jne  ok
// e8 ...                call report_step
// eb ed                 jmp  false_ret
// ok:
// b001 c3               mov al,1 / ret
// ```
//
// ★ 写成 `if (!a()) return false; if (!b()) { c(); return false; } return true;`
//   才会得到 `jne` 分支与尾部的 `jmp`（早期返回）。
//
//@witness func=0x0049117E kind=free
bool run_checks() {
    if (!check_first()) {
        return false;
    }
    if (!check_second()) {
        report_step();
        return false;
    }
    return true;
}

// ===========================================================================
// 9. 创建句柄（0x004AA081，31 字节，/O1）
// ===========================================================================
//
// ```asm
// 33c0                  xor  eax, eax
// 50 50                 push eax / push eax
// 6a03                  push 3
// 50                    push eax
// 6a03                  push 3
// 68 00000040           push 0x40000000
// 68 fc4d4b00           push 0x4B4DFC
// ff15 94f14a00         call dword [g_create_file]  ; 7 参 stdcall（被调方清栈）
// a3 50944c00           mov  [g_handle_out], eax
// c3                    ret
// ```
//
// 形如 `CreateFileW(path, GENERIC_WRITE, 3, 0, OPEN_EXISTING=3, 0, 0)`。
// /O1 用 `xor eax,eax` 复用三个 0 实参。
//
//@witness func=0x004AA081 kind=free
void create_handle() {
    g_handle_out = g_create_file(reinterpret_cast<void*>(0x4b4dfc), 0x40000000, 3, 0, 3, 0, 0);
}

// ===========================================================================
// 10. 句柄就绪检查（0x004AA0A0，31 字节，/O2）
// ===========================================================================
//
// ```asm
// 8b0d 50944c00         mov  ecx, [g_handle_state]
// 83f9fe                cmp  ecx, -2
// 750b                  jne  check
// e8 ...                call create_handle
// 8b0d 50944c00         mov  ecx, [g_handle_state]  ; 调用后重读全局
// check:
// 33c0                  xor  eax, eax
// 83f9ff                cmp  ecx, -1
// 0f95c0                setne al
// c3                    ret
// ```
//
// ★ 返回类型是 `int`（不是 bool）：`xor eax,eax` 清高位后判断，全局因此落 ecx。
//
//@witness func=0x004AA0A0 kind=free
int handle_ready() {
    if (g_handle_state == -2) {
        create_handle();
    }
    return g_handle_state != -1;
}
