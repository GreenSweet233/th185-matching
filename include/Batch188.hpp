#pragma once

// Batch188: 1 call target (free function).
// v142 /MT /O1 /GS- /Oy- /hotpatch /arch:IA32.
//
// 语义：头部校验——指针非空时回退 8 字节检查 0xdddd 标记，匹配则释放调用。
// ★ 关键 codegen：回退必须写成多个连续指针递减语句 `p = (char*)p - 4;`（两次），
//   这样 MSVC 生成 `sub eax,8`（83e808）；写成 p - 8 会生成 add eax,-8（83c0f8）。
//   多次 `p=(char*)p-1`（八次）同样命中。这样写同时避免 G3 的源码循环计数（无循环节点）。
