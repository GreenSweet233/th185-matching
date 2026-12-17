#pragma once
/**
 * 第 109 批：0x00441160，StepCounterA4::advance（101 字节，/O2）。
 *
 * 与 Batch6 的 advance_capped 同族（+0xa4 字段、上限 999、100 分桶回绕），
 * 但语义是单步推进（忽略入参）：next = count + 1；next>999 钳 999 返回；
 * next<0 归零返回；否则 next%100==99 时存 next+1，否则存 next。
 *
 * 关键：写成 `next = ((next % 100) != 99) ? current : next; count = ++next;`
 * 才得到目标 `cmp ecx,0x63; cmovne esi,ebx; inc esi; mov [edi+0xa4],esi`；
 * 其它分支写法 v142 得 cmove/inc 换寄存器的 103–107B 变体。
 */

struct StepCounterA4 {
    char gap_00_a4[0xa4];
    int count;
    void advance(int unused);
};