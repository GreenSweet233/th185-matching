#include "Batch141Rev2.hpp"
#include <intrin.h>

// ===========================================================================
// 0x0049EE85（7 字节，默认 /O2）
// 读取全局 dword 0x4D7508，并在返回前插入 _ReadBarrier()（生成 nop）。
// ===========================================================================
//@witness func=0x0049EE85 kind=cdecl
int __cdecl read_global_4d7508_141rev2() {
    int value = g_4d7508_141rev2;
    _ReadBarrier();
    return value;
}

// ===========================================================================
// 0x0049DF13（38 字节，/O1 /hotpatch /arch:IA32）
// 全局缓存 0x4D73BC 与 0x4C8A4C 不一致时走 noreturn 尾跳 0x49EBA2；
// 否则用 0x49DC88 计算新值，写回缓存并返回。
// ===========================================================================
//@witness func=0x0049DF13 kind=cdecl
int __cdecl remap_cached_global_141rev2(int value) {
    if (g_4d73bc_141rev2 != g_4c8a4c_141rev2) return sub_49eba2_141rev2();
    int result = sub_49dc88_141rev2(value);
    g_4d73bc_141rev2 = result;
    return result;
}

// ===========================================================================
// 0x00493374（11 字节，/O1 /hotpatch /arch:IA32）
// malloc 封装转发：保留 8BFF hotpatch 序言，尾跳 0x49F003。
// ===========================================================================
//@witness func=0x00493374 kind=cdecl
void* __cdecl malloc_thunk_141rev2(unsigned size) {
    return sub_49f003_141rev2(size);
}

// ===========================================================================
// 0x0049337F（27 字节，/O1 /hotpatch /arch:IA32）
// 先对 volatile 局部 result=0 做一次读取，再调用 0x49F051(p) 释放。
// ===========================================================================
//@witness func=0x0049337F kind=cdecl
void __cdecl free_after_volatile_read_141rev2(void* p) {
    volatile int result = 0;
    (void)result;
    sub_49f051_141rev2(p);
}
