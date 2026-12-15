#pragma once
#include "Batch50.hpp"

/**
 * 第 51 批：1 个浮点日志包装（| 地址 | 长度 | 形态 | flags | 逐字节 MATCH）。
 *
 * | 地址 | 长度 | 形态 | flags |
 * |---|---:|---|---|
 * | `0x0045AE40` | 59 | __vectorcall：第 2 个 float(xmm1) 按全局缩放系数修正后截断成 int，再记日志 5 | /O2 |
 *
 * 目标的关键比较序列并不来自 `g <= 1.0f`（NaN 语义不同，v142 给 63 字节），
 * 而来自 **`g != 0.0f && !(g > 1.0f)`**：
 *   movss xmm0,g; ucomiss xmm0,0; lahv; test ah,0x44; jnp skip;
 *   comiss xmm0,1.0; ja skip; divss xmm1,xmm0; skip:
 * 用 `g <= 1.0f` 会生成另一套 load/xmm2 比较（63 字节）。
 * 调用日志对象要 `return 0;`（int）才会在末尾生成 xor eax,eax。
 */

extern float g_scale_4d0fe0;
extern char g_msg_4b9087[];

struct FloatLogProbe51 {
    static int __vectorcall run(float unused, float x);
};
