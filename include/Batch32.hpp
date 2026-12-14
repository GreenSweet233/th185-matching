#pragma once

/**
 * 第 32 批：大对象初始化 + 角度差归一化（写 *out）。
 *
 * ## 1. `0x00433A30`（196 字节）—— 一堆常量赋值
 *
 * 无 prologue、`ret` → 普通 thiscall 无参。
 *
 * ```asm
 * 83a1 14120000 fe         and  dword [ecx+0x1214], 0xFFFFFFFE
 * 8d41 10                  lea  eax, [ecx+0x10]
 * c700 00000000            mov  dword [eax], 0
 * c741 18 ffffffff         mov  dword [ecx+0x18], -1
 * c741 14 ffffffff         mov  dword [ecx+0x14], -1
 * c781 24100000 ffffffff   mov  dword [ecx+0x1024], -1
 * 8989 28100000            mov  dword [ecx+0x1028], ecx
 * c781 2c100000 00000000   mov  dword [ecx+0x102C], 0
 * ... 0x105C..0x11AC（步长 0x30，8 个）= 0
 * 8941 0c                  mov  dword [ecx+0xC], eax
 * c781 1c100000 00000000   mov  dword [ecx+0x101C], 0
 * c781 20100000 00000000   mov  dword [ecx+0x1020], 0
 * 8981 1c120000            mov  dword [ecx+0x121C], eax
 * c781 20120000 00000000   mov  dword [ecx+0x1220], 0
 * c781 24120000 00000000   mov  dword [ecx+0x1224], 0
 * c781 28120000 00000000   mov  dword [ecx+0x1228], 0
 * c3                       ret
 * ```
 *
 * ★ 两个易错点：
 *   1. **赋值顺序必须与目标一致**（`field_18` 在 `field_14` 前，`field_1214` 最先）。
 *   2. **0x105C 那组步长 0x30**（不是紧挨着）→ `int[7][0x0c]` + 一个标量；
 *      第一版写错布局导致 `and` 的偏移落到 +0x10E0。
 *
 * ## 2. `0x00404A10`（142 字节）—— 角度差归一化 + 写 *out
 *
 * 先按角度差归一到 (-PI, PI]（与 `0x00441350` 同），再做有界迭代归一化，最后写 `*out`。
 * `out` 在 `[ebp+8]`、`in` 在 `[ebp+0xC]`、`ret 8` → 普通 thiscall 两参数。
 */

struct BigInit {
    char unknown_0[0xc];
    int* field_c;              ///< +0x0C（= &field_10）
    int field_10;              ///< +0x10
    int field_14;              ///< +0x14
    int field_18;              ///< +0x18
    char unknown_1c[0x101c - 0x1c];
    int field_101c;            ///< +0x101C
    int field_1020;            ///< +0x1020
    int field_1024;            ///< +0x1024
    void* field_1028;          ///< +0x1028（= this）
    int field_102c;            ///< +0x102C
    char unknown_1030[0x2c];
    int field_105c[7][0x0c];   ///< +0x105C 起，步长 0x30
    int field_11ac;            ///< +0x11AC
    char unknown_11b0[0x64];
    unsigned field_1214;       ///< +0x1214
    char unknown_1218[4];
    int* field_121c;           ///< +0x121C（= &field_10）
    int field_1220;            ///< +0x1220
    int field_1224;            ///< +0x1224
    int field_1228;            ///< +0x1228

    void init();
};

struct AngleDiff {
    float value;   ///< +0x00

    void diff_store(float* out, float* in);
};