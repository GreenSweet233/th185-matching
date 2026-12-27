#pragma once

// Batch141Rev：6 个高地址（0x4A4xxx-0x4A9xxx）对象生命周期与标志位辅助函数。
// 以 _ReadBarrier() 还原原版“读字段后 nop”的屏障语义。

extern "C" int* __cdecl sub_49f104_141rev();
extern "C" void __cdecl sub_49d79d_141rev();
extern "C" void __cdecl sub_49f051_141rev(void*);

extern "C" void* __cdecl sub_4a48cc_141rev(void*);
extern "C" void __cdecl sub_4a4b14_141rev(void*);
extern "C" void __cdecl sub_4a4949_141rev(void*);
extern "C" void __cdecl sub_4a46c5_141rev(void*);

extern "C" bool __cdecl sub_4a40ab_141rev(unsigned);
extern "C" int __cdecl sub_4a402b_141rev(void*);
extern "C" int __cdecl sub_4a40d0_141rev(void*);
extern "C" int __cdecl sub_4a0894_one_141rev(void*);
extern "C" int __cdecl sub_4a7f6e_141rev(int);

extern "C" void __cdecl sub_4a6b7e_callee_141rev(void*);
extern "C" int __cdecl sub_4a9eb8_141rev(int);
extern "C" void __cdecl sub_4a9fe1_141rev(void*);
