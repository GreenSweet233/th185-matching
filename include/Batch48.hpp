#pragma once

/**
 * 第 48 批：1 个 cdecl 包装函数（| 地址 | 长度 | 形态 | flags | 逐字节 MATCH）。
 *
 * | 地址 | 长度 | 形态 | flags |
 * |---|---:|---|---|
 * | `0x00491512` | 14 | 先调用 `ensure_state_491520()`；返回 0 时再调用 `fail_state_49EF20()` | /O2 |
 *
 * 目标字节：`e809000000 85c0 0f8401da0000 c3`
 *   call ensure_state_491520 ; test eax,eax ; je fail_state_49EF20 ; ret
 * 注意 je 的目标在 0x49EF20（远处冷块），P1 把 rel32 归零比较，报文字节与目标一致。
 * 两个被调函数的真实语义尚未声明；这里按目标相对位置命名。
 */

extern int __cdecl ensure_state_491520();
extern void __cdecl fail_state_49EF20();

void __cdecl guard_init_491512();
