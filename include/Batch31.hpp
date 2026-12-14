#pragma once

/**
 * 第 31 批：槽位初始化（4 个展开 + 12 个循环）。
 *
 * `0x004607A0`（84 字节，thiscall，`ret 4`）：
 *
 * ```asm
 * c781 54070000 01000000  mov  dword [ecx+0x754], 1
 * 8d81 540b0000           lea  eax, [ecx+0xB54]
 * c781 54080000 01000000  mov  dword [ecx+0x854], 1
 * c781 54090000 01000000  mov  dword [ecx+0x954], 1
 * c781 540a0000 01000000  mov  dword [ecx+0xA54], 1
 * b9 0c000000             mov  ecx, 0xC
 * loop:
 * c700 01000000           mov  dword [eax], 1
 * 8d80 00010000           lea  eax, [eax+0x100]
 * 83e901                  sub  ecx, 1
 * 75ef                    jne  loop
 * c20400                  ret  4
 * ```
 *
 * 与 Batch24 的 `0x00460800` 同族（同样 12×0x100 的 do-while 循环），
 * 但前面多 4 个展开的 `= 1` 写入。
 *
 * ## 三条关键
 *
 * 1. **`ret 4` → 有 1 个栈参数**（`int unused`）；不加参数生成 `c3`，短 2 字节。
 * 2. **必须是 do-while**（`sub ecx,1 / jne` 在循环末尾）。
 * 3. **4 个展开写在前、12 个循环在后** —— 若写成 `for 16` 会被编译器彻底折叠成
 *    单循环（34 字节），所以必须显式 4 个 + do-while 12 个。
 */

struct SlotBlock2 {
    char unknown_0[0x754];    ///< +0x00..+0x754
    int  slots[16][0x40];     ///< +0x754 起，每槽 0x100 字节

    void reset(int unused);
};