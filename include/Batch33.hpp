#pragma once

/**
 * 第 33 批：4 个含 call 的小函数。
 *
 * | 地址 | 长度 | 形态 | 调用约定 | flags |
 * |---|---:|---|---|---|
 * | `0x00490A7C` | 13 | 回调转发（ecx 传参）| stdcall | /O2 |
 * | `0x004921AA` | 24 | 三参 cdecl 转发 | cdecl | /O2 |
 * | `0x00467130` | 31 | RNG 取模 | stdcall | /O2 |
 * | `0x004915E5` | 27 | 资源惰性释放 | cdecl（bool）| `/O1` |
 *
 * ## 1. `0x00490A7C` —— 回调转发
 *
 * ```asm
 * 8b4d08                  mov  ecx, [ebp+8]     ; p -> ecx
 * ff550c                  call dword [ebp+0xC] ; fn
 * 5dc20800                pop  ebp / ret 8
 * ```
 *
 * 回调把第一个参数放 `ecx` → 回调类型是 `__fastcall`（或 `__thiscall`）单参。
 *
 * ## 2. `0x004921AA` —— 三参转发
 *
 * cdecl：`return dispatch4(a, b, c, -1);`。
 *
 * ## 3. `0x00467130` —— RNG 取模
 *
 * ★ 条件必须写 `if (n != 0) return ...; return 0;`（写反会得相反分支布局，长度同为 31 但字节不同）。
 * ★ `div` 是无符号除法 → `rng_next()` 返回 `unsigned`。
 *
 * ## 4. `0x004915E5` —— 资源惰性释放
 *
 * ★ `/O1` 才生成 `or dword [mem],-1`；已通过 `FLAG_OVERRIDES` 指定（同 0x00490258 先例）。
 */

extern int dispatch4(int, int, int, int);
extern unsigned rng_next();
extern void release_res(unsigned);
extern unsigned g_4C8A70;