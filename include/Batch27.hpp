#pragma once

/**
 * 第 27 批：PE32 头校验 + 槽位字符串拷贝。
 *
 * ## 1. `pe32`（49 字节，cdecl）
 *
 * 典型 PE 校验：
 *
 * ```asm
 * 8b4508                  mov  eax, [ebp+8]        ; p
 * b94d5a0000              mov  ecx, 0x5A4D         ; 'MZ'
 * 663908                  cmp  word [eax], cx
 * 751d                    jne  fail
 * 8b483c                  mov  ecx, [eax+0x3C]     ; e_lfanew
 * 03c8                    add  ecx, eax
 * 8139 50450000           cmp  dword [ecx], 0x4550 ; 'PE\0\0'
 * 7510                    jne  fail
 * ba0b010000              mov  edx, 0x10B
 * 33c0                    xor  eax, eax
 * 66395118                cmp  word [ecx+0x18], dx ; Optional Magic = PE32?
 * 0f94c0                  sete al
 * 5dc3                    pop  ebp / ret
 * ```
 *
 * `ret` 无操作数 → **cdecl**（caller 清栈）；参数在 `[ebp+8]`。
 *
 * ## 2. `SlotTable::set`（56 字节，thiscall）
 *
 * ```asm
 * 695508 88000000         imul edx, [ebp+8], 0x88    ; idx * 0x88
 * 8b450c                  mov  eax, [ebp+0xC]        ; src
 * 81c2 c8630000           add  edx, 0x63C8           ; 槽位数组基址
 * 03d1                    add  edx, ecx              ; + this
 * 85c0                    test eax, eax
 * 7418                    je   empty
 * 2bd0                    sub  edx, eax              ; dst - src
 * loop:
 * 8a08                    mov  cl, [eax]
 * 8d4001                  lea  eax, [eax+1]
 * 884c02ff                mov  [edx+eax-1], cl
 * 84c9                    test cl, cl
 * 75f3                    jne  loop
 * 5dc20800                pop  ebp / ret 8
 * empty:
 * c60200                  mov  byte [edx], 0
 * 5dc20800                pop  ebp / ret 8
 * ```
 *
 * `ret 8` → thiscall（ecx = this，参数在栈上，被调方清栈）。
 * `slots` 起始于 `+0x63C8`，元素步长 `0x88`。
 * `src == 0` 时走「置空串」分支。
 *
 * ★ 手写 `while ((*dst++ = *src++) != 0)` 与 `strcpy` 的 `/O2` 输出同为 56 字节。
 */

struct SlotTable {
    char unknown_0[0x63c8];   ///< +0x00..+0x63C8
    char slots[1][0x88];      ///< +0x63C8 起，步长 0x88

    void set(int idx, const char* src);
};
