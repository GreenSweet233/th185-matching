#include "Batch33.hpp"

// ===========================================================================
// 1. 转发调用：栈参数 + ecx 传参（0x00490A7C，13 字节）
// ===========================================================================
//
// ```asm
// 558bec                  push ebp / mov ebp,esp
// 8b4d08                  mov  ecx, [ebp+8]     ; p -> ecx
// ff550c                  call dword [ebp+0xC] ; fn
// 5d                      pop  ebp
// c20800                  ret  8
// ```
//
// `ret 8` → __stdcall 两个栈参数；`mov ecx,[ebp+8]` 说明回调把第一个参数放在 ecx
// → 回调类型是 `__fastcall`（或 `__thiscall`）单参。
//
//@witness func=0x00490A7C kind=stdcall
int __stdcall call_thunk(void* p, int (__fastcall *fn)(void*)) {
    return fn(p);
}

// ===========================================================================
// 2. 三参转发（0x004921AA，24 字节）
// ===========================================================================
//
// ```asm
// 558bec                  push ebp / mov ebp,esp
// 6affff                  push -1
// ff7510                  push dword [ebp+0x10]   ; c
// ff750c                  push dword [ebp+0xC]    ; b
// ff7508                  push dword [ebp+8]      ; a
// e8 ...                  call dispatch4
// 83c410                  add  esp, 0x10
// 5d                      pop  ebp
// c3                      ret
// ```
//
// cdecl 转发：`return dispatch4(a, b, c, -1);`（第 4 个实参是 -1）。
//
//@witness func=0x004921AA kind=free
int forward_three(int a, int b, int c) {
    return dispatch4(a, b, c, -1);
}

// ===========================================================================
// 3. RNG 取模（0x00467130，31 字节，__stdcall）
// ===========================================================================
//
// ```asm
// 558bec                  push ebp / mov ebp,esp
// 837d08 00               cmp  dword [ebp+8], 0   ; n == 0 ?
// 7410                    je   0x467149           ; → return 0
// e8 ...                  call rng_next
// 33d2                    xor  edx, edx
// f77508                  div  dword [ebp+8]      ; n
// 8bc2                    mov  eax, edx           ; 余数
// 5d                      pop  ebp
// c20400                  ret  4
// 33c0                    xor  eax, eax           ; 0x467149
// 5dc20400                pop  ebp / ret 4
// ```
//
// ★ 条件必须写成 `if (n != 0) return ...; return 0;`
//   （写成 `if (n == 0) return 0;` 会得到相反的分支布局，虽然长度仍是 31 但字节不同）
// ★ `div` 是无符号除法 → `rng_next()` 返回 `unsigned`，并 `% (unsigned)n`。
//
//@witness func=0x00467130 kind=stdcall
int __stdcall mod_rng(int n) {
    if (n != 0) {
        return static_cast<int>(rng_next() % static_cast<unsigned>(n));
    }
    return 0;
}

// ===========================================================================
// 4. 资源惰性释放（0x004915E5，27 字节，/O1）
// ===========================================================================
//
// ```asm
// a1 708a4c00             mov  eax, [0x4C8A70]    ; g
// 83f8ff                  cmp  eax, -1
// 740e                    je   0x4915FD            ; 已释放 → 直接返回
// 50                      push eax
// e8 ...                  call release_res
// 830d 708a4c00 ff        or   dword [0x4C8A70], -1  ; g = -1
// 59                      pop  ecx
// 0x4915FD:
// b001                    mov  al, 1
// c3                      ret
// ```
//
// ★ `/O1` 才生成 `or dword [mem],-1`；`/O2` 生成 32 字节（`c705` mov 形式）。
//   已通过 `FLAG_OVERRIDES` 指定本函数用 /O1（同 0x00490258 的先例）。
//
//@witness func=0x004915E5 kind=free
bool ensure_res() {
    const unsigned v = g_4C8A70;
    if (v != 0xffffffffu) {
        release_res(v);
        g_4C8A70 |= 0xffffffffu;
    }
    return true;
}