#pragma once

/**
 * 第 111 批：v143（MSVC 14.44.35207）逐字节 MATCH 的 5 个函数（组 A）。
 * 依据 ledger/toolchain-version-conflict-proposal.md + AGENTS.md 附录 C 授权；
 * tools/check_bytes.py 的 COMPILER_OVERRIDES 只对这些地址选 v143。
 *
 * | 地址 | 长度 | 函数 |
 * |---|---:|---|
 * | 0x00404CE0 | 43 | ListNode111::unlink（双向链表摘除，v142 41B edx 版） |
 * | 0x0045DE30 | 65 | IntervalCls111::method(delta) 区间除法 |
 * | 0x0045DE80 | 62 | CounterCls111::advance() 计数器推进/钳位 |
 * | 0x00470FD0 | 74 | skip_line(char*, int*) __fastcall 行尾跳过 |
 * | 0x00402790 | 103 | Rng::rand_u16() 16 位随机数（xorshift 寄存器+临界区） |
 */

struct ListNode111 { char unknown_0[4]; ListNode111* next; ListNode111* prev; void unlink(); };
struct IntervalCls111 { char unknown_0[0x74]; int field74; char unknown_1[4]; int field7c; int method(int delta); };
struct CounterCls111 { char unknown_0[0xb8]; int cur; int zeroed; int counter; int limit; void advance(); };
struct Section111 { int unknown[6]; };
struct CriticalSections111 { Section111 cs[14]; unsigned char depth[14]; bool enabled; };
struct Rng { unsigned short seed; unsigned int generation_count; unsigned short rand_u16(); };
extern"C" CriticalSections111 g_CriticalSections111;
extern"C" __declspec(dllimport) void __stdcall EnterCriticalSection111(Section111* section);
extern"C" __declspec(dllimport) void __stdcall LeaveCriticalSection111(Section111* section);
