#pragma once

/**
 * 第 34 批：8 个含 call 的小函数。
 *
 * | 地址 | 长度 | 形态 | flags |
 * |---|---:|---|---|
 * | `0x00490562` | 12 | 间接调用全局函数指针 | /O2 |
 * | `0x0049D79D` | 16 | 五零参数调用 | /O1 |
 * | `0x0049EB60` | 18 | 两常量实参调用 | /O1 |
 * | `0x0049C1D6` | 26 | 取缓冲区后 memset 清零 | /O2 |
 * | `0x0048F95B` | 21 | 非零取反（`? 0 : -1`）| /O1 |
 * | `0x0049FD11` | 26 | 资源惰性释放（stdcall 版）| /O1 |
 * | `0x004A3A4F` | 26 | 条件调用 | /O1 |
 * | `0x0049F104` | 19 | 取对象 + 偏移 | /O2 |
 *
 * ## 几条要点
 *
 * - `0x00490562`：`call dword [0x4AF14C]` → 源码是全局函数指针变量。
 * - `0x0049D79D`：/O1 用 `xor eax,eax` 复用 5 个零参数；/O2 是 `6a00`×5。
 * - `0x0048F95B`：`neg/sbb/neg/dec` = `call1(x) ? 0 : -1`。
 * - `0x0049F104`：★ 必须写 `if (p == 0) return 默认; return p + 0x10;`；
 *   写反会得到 `je` 跳转（同长度 19，字节不同）。
 */

extern void (__stdcall *g_4AF14C)(void*);
extern void call5(int, int, int, int, int);
extern void call2(void*, void*);
extern void* getbuf();
extern int call1(int);
extern unsigned g_4C8A9C;
extern void __stdcall rel2(unsigned);
extern int g_4D74D4;
extern int g_4D74D8;
extern int apply_step(int);
extern void* get9();