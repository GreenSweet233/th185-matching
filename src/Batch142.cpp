#include "Batch142.hpp"

namespace {
struct Ptr1a47_142 {
    char unknown_0[0x38];
    void* f38;
};
}  // namespace

// ===========================================================================
// 0x004A1A47（62 字节，/O1 /hotpatch /arch:IA32）
// 取全局对象；其 +0x38 缓冲为空时 calloc(0x24) 并 free(0)，失败写 errno=0xc。
// 成功返回缓冲指针，失败返回 0。
// ===========================================================================
//@witness func=0x004A1A47 kind=cdecl
extern "C" void* __cdecl ensure_buffer_142() {
    Ptr1a47_142* p = (Ptr1a47_142*)get_49fc30_142();
    if (p) {
        void* buf = p->f38;
        if (buf) {
            return buf;
        }
        p->f38 = malloc_49f003_142(0x24);
        free_49f051_142(0);
        buf = p->f38;
        if (buf) {
            return buf;
        }
    }
    *err_49f104_142() = 0xc;
    return 0;
}

// ===========================================================================
// 0x0049E1F9（79 字节，/O1 /hotpatch /arch:IA32）
// 溢出校验：n<0x3fffffff、count<0xffffffff/size、~bytes>n*4；
// 通过后 calloc(n*4 + count*size, 1) 并 free(0)。
// ===========================================================================
//@witness func=0x0049E1F9 kind=cdecl
void* __cdecl checked_calloc_142(unsigned n, unsigned count, unsigned size) {
    if (n >= 0x3fffffff) {
        return 0;
    }
    unsigned c = count;
    unsigned total = 0xffffffffu / size;
    if (c >= total) {
        return 0;
    }
    unsigned bytes = c * size;
    unsigned base = n << 2;
    if (~base <= bytes) {
        return 0;
    }
    void* p = calloc_4a0c02_142(base + bytes, 1);
    free_49f051_142(0);
    return p;
}

// ===========================================================================
// 0x004A4C16（80 字节，/O1 /hotpatch /arch:IA32）
// 引用计数槽替换：旧值非空时释放并按需拆除，特殊哨兵 0x4C8B48 跳过拆除。
// ===========================================================================
//@witness func=0x004A4C16 kind=cdecl
void* __cdecl replace_ref_142(void** slot, void* newp) {
    void* n = newp;
    void** s = slot;
    if (!n || !s) {
        return 0;
    }
    void* old = *s;
    if (old == n) {
        return n;
    }
    *s = n;
    sub_4a48cc_142(n);
    if (old) {
        sub_4a4b14_142(old);
        if (*(int*)((char*)old + 0xc) == 0 && old != (void*)0x4c8b48) {
            sub_4a4949_142(old);
        }
    }
    return n;
}

// ===========================================================================
// 0x0049C037（78 字节，/O1 /hotpatch /arch:IA32）
// 查表项 >=0 或类型已等于 flag 时返回 true；否则向 h 写入当前类型与有符号索引。
// ===========================================================================
//@witness func=0x0049C037 kind=thiscall
bool Obj142C037::check(unsigned char idx) {
    short* tbl = get_4a1224_142();
    if (tbl[idx] >= 0) {
        return true;
    }
    int t = h.get();
    if (t == (int)flag) {
        return true;
    }
    h.set(t);
    h.set((signed char)idx);
    return false;
}
