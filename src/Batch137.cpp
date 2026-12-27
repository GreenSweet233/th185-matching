#include "Batch137.hpp"

// ===========================================================================
// 0x004A36EE（80 字节，/O1 /hotpatch /arch:IA32）
// 取环境块（导入 4AF04C）→ 用 0x4A3633 求双 NUL 结尾并算字节数（偶数）→
// 分配副本并复制 → 0x49F051(0) → 释放原环境块（导入 4AF048）。失败返回 0。
// ===========================================================================
//@witness func=0x004A36EE kind=cdecl
void* __cdecl get_env_copy_135() {
    void* env = imp_4af04c_135();
    void* copy;
    if (!env) {
        copy = 0;
    } else {
        unsigned size = (unsigned)((char*)sub_4a3633_135(env) - (char*)env) & 0xfffffffe;
        copy = sub_49f003_135(size);
        if (copy) sub_492e00_135(copy, env, size);
        sub_49f051_135(0);
        imp_4af048_135(env);
    }
    return copy;
}

// ===========================================================================
// 0x0049F003（78 字节，/O1 /hotpatch /arch:IA32）
// 分配封装：size > 0xFFFFFFE0 失败；size==0 归一为 1；HeapAlloc 失败则经
// 0x49EE85 / 0x49DA5A 初始化并重试；最终失败写 errno=0xC 返回 0。
// ===========================================================================
//@witness func=0x0049F003 kind=cdecl
void* __cdecl malloc_135(unsigned size) {
    if (size > 0xffffffe0u) {
        *sub_49f104_135() = 0xc;
        return 0;
    }
    if (size == 0) size = 1;
    for (;;) {
        void* p = imp_4af0fc_135(g_4d7a68, 0, size);
        if (p) return p;
        if (!sub_49ee85_135()) break;
        if (!sub_49da5a_135(size)) break;
    }
    *sub_49f104_135() = 0xc;
    return 0;
}

// ===========================================================================
// 0x004A0C02（93 字节，/O1 /hotpatch /arch:IA32）
// calloc 封装：n!=0 时检查 n*size 溢出（>0xFFFFFFE0）；total==0 归一为 1；
// HeapAlloc(flag=8) 失败经 0x49EE85/0x49DA5A 重试；失败 errno=0xC。
// ===========================================================================
//@witness func=0x004A0C02 kind=cdecl
void* __cdecl calloc_135(unsigned n, unsigned size) {
    if (n != 0 && 0xffffffe0u / n < size) {
        *sub_49f104_135() = 0xc;
        return 0;
    }
    unsigned total = n * size;
    if (total == 0) total = 1;
    for (;;) {
        void* p = imp_4af0fc_135(g_4d7a68, 8, total);
        if (p) return p;
        if (!sub_49ee85_135()) break;
        if (!sub_49da5a_135(total)) break;
    }
    *sub_49f104_135() = 0xc;
    return 0;
}

// ===========================================================================
// 0x0049DA5A（45 字节，/O1 /hotpatch /arch:IA32 /guard:cf）
// 从 0x49DA87 取回调指针；非空则经 CFG guard 校验后调用 fn(size)，
// 结果非 0 返回 1，否则（含取不到回调）返回 0。
// ===========================================================================
//@witness func=0x0049DA5A kind=cdecl
int __cdecl guard_call_135(unsigned size) {
    typedef int (__cdecl *Fn)(unsigned);
    Fn fn = (Fn)sub_49da87_135();
    if (fn == 0) return 0;
    int r = fn(size);
    if (r == 0) return 0;
    return 1;
}
