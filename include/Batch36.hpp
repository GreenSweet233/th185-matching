#pragma once

/**
 * 第 36 批：4 个含 call 的小函数。
 *
 * | 地址 | 长度 | 形态 | flags |
 * |---|---:|---|---|
 * | `0x0049119D` | 23 | `if (!flag) { a(); b(); }` | /O2 |
 * | `0x004AA0BF` | 23 | 关闭句柄（哨兵 -1/-2）| /O2 |
 * | `0x00490AE1` | 38 | 链表查找（返回 int 0/1）| /O1 |
 * | `0x0048F906` | 40 | 条件初始化 | /O1 |
 *
 * 要点：
 * - `0x00490AE1` 返回类型是 `int`（/O1 下 `return 1` = `33c0 40`），不是 bool。
 * - `0x004AA0BF` 两个哨兵值 -1/-2 跳过，否则间接调用全局函数指针。
 */

extern void hdr_a();
extern void hdr_b();
extern void hdr_a(void*);
extern void hdr_b(void*);
extern unsigned g_4C9450;
extern void (__stdcall *close_4AF08C)(unsigned);
extern char* fn_491512();
extern unsigned char g_4D6F88;