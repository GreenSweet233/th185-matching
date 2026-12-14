#pragma once

/**
 * 第 38 批：10 个含 call 的小函数（成员/资源/转发/校验）。
 *
 * | 地址 | 长度 | 形态 | flags |
 * |---|---:|---|---|
 * | `0x00405910` | 27 | `__vectorcall float`：随机数 × 缩放常量 | /O2 |
 * | `0x0048A790` | 24 | 成员：`manager->release(value)` 返回 0 时清零 | /O2 |
 * | `0x0048A850` | 34 | 成员：设置标志位后递归遍历链表（自调用）| /O2 |
 * | `0x0048F8E9` | 29 | 空闲且 !flag 时 `_InterlockedExchange` 清零全局 | /O2 |
 * | `0x0048FD03` | 12 | `return stdcall_fn(8);` | /Os |
 * | `0x0048FDDE` | 14 | `return cdecl_fn(p);` | /Os |
 * | `0x00490E91` | 31 | 条件释放 + 两字段清零 | /O1 |
 * | `0x0049117E` | 31 | 两段式布尔校验 | /O1 |
 * | `0x004AA081` | 31 | CreateFileW 形态的 7 参 stdcall 调用 | /O1 |
 * | `0x004AA0A0` | 31 | 句柄哨兵检查（返回 int，不是 bool）| /O2 |
 *
 * 要点：
 * - `0x0048FD03` / `0x0048FDDE`：返回值被使用 → 不尾调用；/O2 会变 `jmp`，/Os 保留 `call`。
 * - `0x004AA0A0`：返回类型是 `int` → 才有 `xor eax,eax; cmp ecx,-1; setne al`。
 * - `0x0048F8E9`：`xor eax,eax; mov ecx,imm; xchg [ecx],eax` 来自 `_InterlockedExchange`。
 * - `0x00405910`：`float` 返回落 xmm0 → `__vectorcall`。
 */

struct OwnedSlot {
    int pointer;
    char owned;
    static void release_slot(OwnedSlot* slot);
};

struct HandleSlot {
    int value;
    void release();
};

struct Manager {
    int release(int);
};

struct Markable;

struct MarkNode {
    Markable* obj;
    MarkNode* next;
};

struct Markable {
    char unknown_0[0x534];
    unsigned flags;
    char unknown_1[0x60];
    MarkNode* head;
    void mark();
    void unmark();
};

extern int __stdcall call_stdcall_int(int);
extern int call_cdecl_ptr(void*);
extern void release_int(int);
extern void create_handle();
extern bool check_first();
extern bool check_second();
extern void report_step();
extern float roll_uniform();
extern float g_roll_scale;
extern int is_idle();
extern long g_idle_flag;
extern void* (__stdcall *g_create_file)(const void*, unsigned, unsigned, void*, unsigned, unsigned, void*);
extern void* g_handle_out;
extern int g_handle_state;
