#include "Batch35.hpp"

// ===========================================================================
// 1. 取返回值 + 偏移（0x00490B82，9 字节）
// ===========================================================================
//
// ```asm
// e8 ...                call fn_491512
// 83c010                add  eax, 0x10
// c3                    ret
// ```
//
//@witness func=0x00490B82 kind=free
char* offset_ten_ptr() {
    return fn_491512() + 0x10;
}

// ===========================================================================
// 2. 比较取反（0x00491F06，31 字节，/O1）
// ===========================================================================
//
// ```asm
// 558bec                push ebp / mov ebp,esp
// 8b4508                mov  eax, [ebp+8]     ; p
// 83c004                add  eax, 4
// 50                    push eax             ; arg2 = p + 4
// 8d4104                lea  eax, [ecx+4]    ; &this->f4（f4 在 +4，前面还有字段）
// 50                    push eax             ; arg1
// e8 ...                call cmp_pair
// f7d8                  neg  eax
// 59                    pop  ecx
// 1ac0                  sbb  al, al
// 59                    pop  ecx
// fec0                  inc  al
// 5dc20400              pop ebp / ret 4
// ```
//
// `neg/sbb/inc` = 「== 0」；/O2 会变成 `83c408 85c0 0f94c0`（31 字节但字节不同）。
//
//@witness func=0x00491F06 kind=thiscall
bool EqSlot::eq(void* p) {
    return cmp_pair(&f4, reinterpret_cast<char*>(p) + 4) == 0;
}

// ===========================================================================
// 3. 成员调用转发（0x0048A7B0，17 字节）
// ===========================================================================
//
// ```asm
// 558bec                push ebp / mov ebp,esp
// ff7508                push [ebp+8]        ; a
// ff31                  push dword [ecx]    ; f0
// e8 ...                call emit_pair      ; __stdcall 两参
// 5d                    pop  ebp
// c20400                ret  4
// ```
//
// 被调方是 `__stdcall`（自己清 8 字节）→ 本函数只剩 `ret 4`。
//
//@witness func=0x0048A7B0 kind=thiscall
void CallSlot::call(int a) {
    emit_pair(f0, a);
}

// ===========================================================================
// 4. 嵌套调用（0x004A32BD，19 字节，/O1）
// ===========================================================================
//
// ```asm
// 68 447a4d00           push 0x4D7A44
// e8 ...                call alloc_one
// 50                    push eax
// e8 ...                call consume_one
// 59 59                 pop ecx ×2
// c3                    ret
// ```
//
// `consume_one(alloc_one((void*)0x4D7A44))`。
//
//@witness func=0x004A32BD kind=free
void nested_call() {
    consume_one(alloc_one(reinterpret_cast<void*>(0x4d7a44)));
}

// ===========================================================================
// 5. 出错时报错并返回 false（0x00493B5A，31 字节）
// ===========================================================================
//
// ```asm
// e8 ...                call check_pre
// 84c0                  test al, al
// 7513                  jne  ok
// e8 ...                call err_slot
// c700 16000000         mov  dword [eax], 0x16
// e8 ...                call notify_zero5
// 32c0                  xor  al, al
// c3                    ret
// ok:
// b001                  mov  al, 1
// c3                    ret
// ```
//
// ★ 必须写 `if (!check_pre()) { ...; return false; } return true;`
//   （写成 `if (check_pre()) return true;` 会得到 `je` 版本，长度同 31 但字节不同）
//
//@witness func=0x00493B5A kind=free
bool err_notify() {
    if (!check_pre()) {
        *err_slot() = 0x16;
        notify_zero5();
        return false;
    }
    return true;
}

// ===========================================================================
// 6/7. 成员函数指针转发（0x00492344 16 字节 / 0x00492354 19 字节）
// ===========================================================================
//
// 0x00492344:
//   558bec                push ebp / mov ebp,esp
//   ff7510                push [ebp+0x10]     ; c
//   8b4d08                mov  ecx, [ebp+8]   ; a -> ecx
//   ff550c                call dword [ebp+0xC] ; fn
//   5dc20c00              pop  ebp / ret 0xC
//
// 0x00492354:
//   558bec                push ebp / mov ebp,esp
//   ff7514                push [ebp+0x14]     ; d
//   8b4d08                mov  ecx, [ebp+8]   ; a -> ecx
//   ff7510                push [ebp+0x10]     ; c
//   ff550c                call dword [ebp+0xC] ; fn
//   5dc21000              pop  ebp / ret 0x10
//
// ★ 形态是「ecx = a + 栈参数」→ 不是普通函数指针（__fastcall 会用 edx），
//   而是**成员函数指针**：`(a->*fn)(c)`。
//
// ★ 踩坑：struct/typedef 放 cpp 匿名 namespace 时，MSVC 会**整个丢弃 .text**
//   （obj 里只剩 .drectve/.debug$S/.chks64）。改成 static 成员（签名带 `::`）
//   后走「成员函数」路径 → hpp 整体带入 → 生成正常。
//
//@witness func=0x00492344 kind=stdcall
int __stdcall MemberCaller::call1(void* a, MP1 fn, int c) {
    return (static_cast<CbObj*>(a)->*fn)(c);
}

//@witness func=0x00492354 kind=stdcall
int __stdcall MemberCaller::call2(void* a, MP2 fn, int c, int d) {
    return (static_cast<CbObj2*>(a)->*fn)(c, d);
}

// ===========================================================================
// 8. 双字段校验（0x0049D001 + 0x0049D023，各 34 字节，同源）
// ===========================================================================
//
// ```asm
// 8b4108                mov  eax, [ecx+8]     ; f8
// 85c0                  test eax, eax
// 7513                  jne  L1
// e8 ...                call err_slot
// c700 16000000         mov  dword [eax], 0x16
// e8 ...                call notify_zero5
// 32c0                  xor  al, al
// c3                    ret
// L1:
// 3b4104                cmp  eax, [ecx+4]
// 77e8                  ja   err            ; 无符号比较！
// b001                  mov  al, 1
// c3                    ret
// ```
//
// ★ `ja`（无符号）不是 `jg`（有符号）→ 两个字段都是 `unsigned`。
// ★ 两个分支都要「先报错再 return false」，直接写两段（不要 goto，G4 禁 goto）。
// ★ 0x0049D023 与 0x0049D001 除 call 的 rel32 外字节完全相同 → 同源。
//
//@witness func=0x0049D001+0x0049D023 kind=thiscall
bool DblSlot::check() {
    const unsigned v = f8;
    if (v == 0) {
        *err_slot() = 0x16;
        notify_zero5();
        return false;
    }
    if (v > f4) {
        *err_slot() = 0x16;
        notify_zero5();
        return false;
    }
    return true;
}
