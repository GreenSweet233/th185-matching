#pragma once

/**
 * 第 29 批：从全局 id 选对象 + 角度差归一化。
 *
 * ## 1. `0x004407A0`（66 字节）—— 按全局 id 选全局对象
 *
 * 与 Batch28 的 `0x00440330` 同构，区别：
 *   - id 来自全局 `[0x579C04]`，不是栈参数
 *   - **无参数**（`ret` 无操作数 → cdecl 自由函数）
 *
 * | id | 读取 |
 * |---|---|
 * | `0x1D` | `*(*(0x4D7AD8) + 0x3464)` |
 * | `0` | `*(*(0x4D7AE0) + 0x7C5570)` |
 * | `1` | `*(*(0x4D7AEC) + 0x0C)` |
 * | 其他 | `*(*(0x4D7AF4) + id*4 + 0x4EBC)` |
 *
 * ## 2. `0x00441350`（71 字节）—— 角度差归一化到 (-PI, PI]
 *
 * ```asm
 * f30f1025 1cc84b00       movss  xmm4, [0x4BC81C]     ; +PI
 * 0f28d0                  movaps xmm2, xmm0           ; xmm2 = a
 * 0f28da                  movaps xmm3, xmm2
 * f30f5cd9                subss  xmm3, xmm1           ; d = a - b
 * 0f2fdc                  comiss xmm3, xmm4
 * 7610                    jbe    L1                  ; if (d <= PI)
 * f30f580d 50c84b00       addss  xmm1, [0x4BC850]     ; b + 2PI
 * f30f5cd1                subss  xmm2, xmm1           ; a - (b + 2PI)
 * 0f28c2                  movaps xmm0, xmm2
 * c3                      ret
 * L1:
 * 0f28c1                  movaps xmm0, xmm1
 * f30f5cc2                subss  xmm0, xmm2           ; b - a
 * 0f2fc4                  comiss xmm0, xmm4
 * 7610                    jbe    L2
 * f30f5c0d 50c84b00       subss  xmm1, [0x4BC850]     ; b - 2PI
 * f30f5cd1                subss  xmm2, xmm1           ; a - (b - 2PI)
 * 0f28c2                  movaps xmm0, xmm2
 * c3                      ret
 * L2:
 * 0f28c3                  movaps xmm0, xmm3           ; 返回 d
 * c3                      ret
 * ```
 *
 * | 条件 | 返回 |
 * |---|---|
 * | `a - b > PI` | `a - (b + 2PI)` |
 * | `b - a > PI` | `a - (b - 2PI)` |
 * | 其他 | `a - b` |
 *
 * `__vectorcall`：float 参数在 `xmm0`/`xmm1`，返回在 `xmm0`。
 * 写成自由函数（`self` 占 `ecx`、不用）—— 成员函数会多一次参数搬运（见 Batch23）。
 */

extern char* g_p_4D7AD8;
extern char* g_p_4D7AE0;
extern char* g_p_4D7AEC;
extern char* g_p_4D7AF4;
extern int g_579C04;

constexpr float kPi = 3.1415927410125732f;
constexpr float k2Pi = 6.2831854820251465f;