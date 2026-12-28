#pragma once

// Batch155：4 个新匹配函数（int3 边界修正后露出的尾跳 thunk，/O2 /hotpatch /arch:IA32）。
//
// 与 Batch153/Batch154 同型：`8bff`（mov edi,edi，hotpatch 2 字节序言）
// + 空栈帧 `push ebp; mov ebp, esp; pop ebp` + `jmp <impl>`。
// 4 个函数均无 call 引用（不是 call 目标）；原先 function_extent 只在「已见 ret」之后
// 才在 int3 处停，把这些 noreturn 尾跳 thunk 后面的邻居函数也吞进了 extent。

extern "C" void* __cdecl tail_495d7a_155(void* a);
extern "C" void* __cdecl tail_4a7536_155(void* a, void* b, void* c, void* d);
extern "C" void* __cdecl tail_4a7b4e_155(void* a, void* b, void* c, void* d);
extern "C" void __cdecl tail_4ab1f0_155();
