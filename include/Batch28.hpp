#pragma once

/**
 * 第 28 批：按 id 选全局对象（4 路线 + 默认表）。
 *
 * `0x00440330`（78 字节，stdcall 自由函数）：
 *
 * ```asm
 * 8b4d08                  mov  ecx, [ebp+8]        ; id
 * 83f91d                  cmp  ecx, 0x1D
 * 750f                    jne  next1
 * a1 d87a4d00             mov  eax, [0x4D7AD8]
 * 8b80 64340000           mov  eax, [eax+0x3464]
 * 5dc20400                pop  ebp / ret 4
 * next1:
 * 85c9                    test ecx, ecx
 * 750f                    jne  next2
 * a1 e07a4d00             mov  eax, [0x4D7AE0]
 * 8b80 70557c00           mov  eax, [eax+0x7C5570]
 * next2:
 * 83f901                  cmp  ecx, 1
 * 750c                    jne  dflt
 * a1 ec7a4d00             mov  eax, [0x4D7AEC]
 * 8b400c                  mov  eax, [eax+0xC]
 * dflt:
 * a1 f47a4d00             mov  eax, [0x4D7AF4]
 * 8b8488 bc4e0000         mov  eax, [eax+ecx*4+0x4EBC]
 * ```
 *
 * | id | 读取 |
 * |---|---|
 * | `0x1D` | `*(*(0x4D7AD8) + 0x3464)` |
 * | `0` | `*(*(0x4D7AE0) + 0x7C5570)` |
 * | `1` | `*(*(0x4D7AEC) + 0x0C)` |
 * | 其他 | `*(*(0x4D7AF4) + id*4 + 0x4EBC)` |
 *
 * `ret 4` → 1 个栈参数 + 被调方清栈，函数体不碰 `ecx` → `__stdcall` 自由函数。
 * 四个全局指针是 `mov eax,[绝对地址]`（`a1`）形式，声明为全局指针变量（仅 extern）。
 */

extern char* g_p_4D7AD8;
extern char* g_p_4D7AE0;
extern char* g_p_4D7AEC;
extern char* g_p_4D7AF4;