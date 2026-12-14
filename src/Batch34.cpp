#include "Batch34.hpp"

// ★ 不用 <string.h>：check_structure.py 的 `in_body` 只按行号比较、不比对文件，
//   `#include <string.h>` 里头文件第 79-81 行的 IfStmt 会被误算成本函数的分支
//   （branch_excess FAIL）。改成直接 extern "C" 声明 memset。
extern "C" void* memset(void*, int, unsigned);

// ===========================================================================
// 1. 间接调用全局函数指针（0x00490562，12 字节）
// ===========================================================================
//
// ```asm
// 68 00734d00           push 0x4D7300
// ff15 4cf14a00         call dword [0x4AF14C]   ; 全局函数指针
// c3                    ret
// ```
//
// 间接调用（`call dword [mem]`）→ 全局函数指针变量。
//
//@witness func=0x00490562 kind=free
void call_global_ptr() {
    g_4AF14C(reinterpret_cast<void*>(0x4d7300));
}

// ===========================================================================
// 2. 五零参数调用（0x0049D79D，16 字节，/O1）
// ===========================================================================
//
// ```asm
// 33c0                  xor eax, eax
// 50 50 50 50 50        push eax ×5
// e8 ...                call call5
// 83c414                add esp, 0x14
// c3                    ret
// ```
//
// 5 个实参全为 0：/O1 用 `xor eax,eax` 复用，/O2 则 `6a00`×5（19 字节）。
//
//@witness func=0x0049D79D kind=free
void zero5() {
    call5(0, 0, 0, 0, 0);
}

// ===========================================================================
// 3. 两常量参数调用（0x0049EB60，18 字节，/O1）
// ===========================================================================
//
// ```asm
// 68 f8154b00           push 0x4B15F8
// 68 78154b00           push 0x4B1578
// e8 ...                call call2
// 59 59                 pop ecx ×2
// c3                    ret
// ```
//
// cdecl 两常量实参：push 逆序 → `call2(0x4B1578, 0x4B15F8)`。
//
//@witness func=0x0049EB60 kind=free
void two_consts() {
    call2(reinterpret_cast<void*>(0x4b1578), reinterpret_cast<void*>(0x4b15f8));
}

// ===========================================================================
// 4. 取缓冲区后清零（0x0049C1D6，26 字节）
// ===========================================================================
//
// ```asm
// e8 ...                call getbuf
// 85c0                  test eax, eax
// 7410                  je   done
// 6800200000            push 0x2000
// 6a00                  push 0
// 50                    push eax
// e8 ...                call 0x491360   ; memset
// 83c40c                add esp, 0xC
// c3                    ret
// ```
//
// `memset(p, 0, 0x2000)` —— cdecl 三实参，push 逆序（size, 0, p）。
//
//@witness func=0x0049C1D6 kind=free
void getbuf_memset() {
    void* const p = getbuf();
    if (p != 0) {
        memset(p, 0, 0x2000);
    }
}

// ===========================================================================
// 5. 非零取反（0x0048F95B，21 字节，/O1）
// ===========================================================================
//
// ```asm
// 558bec                push ebp / mov ebp,esp
// ff7508                push [ebp+8]
// e8 ...                call call1
// f7d8                  neg  eax
// 59                    pop  ecx
// 1bc0                  sbb  eax, eax
// f7d8                  neg  eax
// 48                    dec  eax
// 5dc3                  pop ebp / ret
// ```
//
// `call1(x) ? 0 : -1` —— `neg/sbb/neg/dec` 是把「非零→0、零→-1」写成无分支。
//
//@witness func=0x0048F95B kind=free
int nonzero_negate(int x) {
    return call1(x) ? 0 : -1;
}

// ===========================================================================
// 6. 资源惰性释放（0x0049FD11，26 字节，/O1）
// ===========================================================================
//
// 与 Batch33 的 0x004915E5 同型，区别：
//   - 全局变量是 0x4C8A9C
//   - 释放函数是 `__stdcall`（没有 `pop ecx` 清栈）
//
//@witness func=0x0049FD11 kind=free
bool ensure_res2() {
    const unsigned v = g_4C8A9C;
    if (v != 0xffffffffu) {
        rel2(v);
        g_4C8A9C |= 0xffffffffu;
    }
    return true;
}

// ===========================================================================
// 7. 条件调用（0x004A3A4F，26 字节，/O1）
// ===========================================================================
//
// ```asm
// a1 d4744d00           mov eax, [0x4D74D4]
// 3b05 d8744d00         cmp eax, [0x4D74D8]
// 750c                  jne done
// 50                    push eax
// e8 ...                call apply_step
// 59                    pop ecx
// a3 d4744d00           mov [0x4D74D4], eax
// c3                    ret
// ```
//
// `if (g_a == g_b) g_a = apply_step(g_a);`
//
//@witness func=0x004A3A4F kind=free
void cond_call() {
    if (g_4D74D4 == g_4D74D8) {
        g_4D74D4 = apply_step(g_4D74D4);
    }
}

// ===========================================================================
// 8. 取对象 + 偏移（0x0049F104，19 字节）
// ===========================================================================
//
// ```asm
// e8 ...                call get9
// 85c0                  test eax, eax
// 7506                  jne  plus10
// b8 948a4c00           mov  eax, 0x4C8A94   ; 默认对象
// c3                    ret
// plus10:
// 83c010                add  eax, 0x10
// c3                    ret
// ```
//
// ★ 必须写 `if (p == 0) return 默认; return p + 0x10;`（`jne` 跳的是 add 路径）；
//   写成 `if (p) return p+0x10;` 会得到 `je` 跳转（同长度 19 但字节不同）。
//
//@witness func=0x0049F104 kind=free
void* get_plus_10() {
    void* const p = get9();
    if (p == 0) {
        return reinterpret_cast<void*>(0x4c8a94);
    }
    return reinterpret_cast<char*>(p) + 0x10;
}