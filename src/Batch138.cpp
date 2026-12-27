#include "Batch138.hpp"

// ===========================================================================
// 0x004A7E63（105 字节，/O1 /hotpatch /arch:IA32）
// realloc 封装：p==0 → 0x49F003(size)；size==0 → 0x49F051(p) 返回 0；
// size>0xFFFFFFE0 → errno=0xC 返回 0；否则 HeapReAlloc(flag=0) 失败经
// 0x49EE85 / 0x49DA5A 重试；最终失败 errno=0xC。
// ===========================================================================
//@witness func=0x004A7E63 kind=cdecl
void* __cdecl realloc_138(void* p, unsigned size) {
    if (!p) return sub_49f003_138(size);
    if (size == 0) {
        sub_49f051_138(p);
        return 0;
    }
    if (size > 0xffffffe0u) {
        *sub_49f104_138() = 0xc;
        return 0;
    }
    for (;;) {
        void* q = imp_4af180_138(g_4d7a68, 0, p, size);
        if (q) return q;
        if (!sub_49ee85_138()) break;
        if (!sub_49da5a_138(size)) break;
    }
    *sub_49f104_138() = 0xc;
    return 0;
}
