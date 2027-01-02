#pragma once

// Batch190: 1 vtable slot target (.rdata vtable array, not a direct call target).
// 1 address, v142 /MT /O2 /GS- /Oy-.
//
// 语义：若全局状态标志含 0x4000 则直接返回；否则调用状态机 stop、
// 按 T->f30 非零触发 vtable 第 7 槽 (v6)、调 f_46a1b0(1)、
// 置 v |= 0x44000 并清 d4。
// ★ 关键 codegen：vtable 调用必须写成真实 C++ virtual 成员（7 个虚方法），
//   /O2 才会生成 `8b01 ff5018`（call [eax+0x18]）而不是 mov+call eax；
//   46a1b0 需 __fastcall 才生成 mov ecx,1 形式；d4=0 需 volatile 指针写法。
