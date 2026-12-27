#include "Batch132.hpp"
#include <intrin.h>
#include <string.h>
#include <wchar.h>

namespace {
struct Bind132 {
    void init(int arg1, int arg2, int arg3, int arg4);
};
struct Bind2_132 {
    void init(int arg1, int arg2, int arg3, int arg4);
};
struct SFree132 {
    void* f0;
    void* f4;
    void* f8;
    char gap[0x24];
    void* f30;
    void* f34;
};
struct Fmt132 {
    int a;
    int b;
    int c;
    int d;
    int e;
    unsigned char flag;
    char tail[3];
};
}  // namespace

// ===========================================================================
// 0x0049629C（30 字节，/O1 /hotpatch /arch:IA32）
// 5 参构造转发：首参作为 this，其余 4 参传给 init，返回首参。
// ===========================================================================
//@witness func=0x0049629C kind=cdecl
void* __cdecl ctor_9629c_132(void* self, int arg1, int arg2, int arg3, int arg4) {
    reinterpret_cast<Bind132*>(self)->init(arg1, arg2, arg3, arg4);
    return self;
}

// ===========================================================================
// 0x004962BA（30 字节，/O1 /hotpatch /arch:IA32）
// 同型 B：转发到另一个 init 符号。
// ===========================================================================
//@witness func=0x004962BA kind=cdecl
void* __cdecl ctor_962ba_132(void* self, int arg1, int arg2, int arg3, int arg4) {
    reinterpret_cast<Bind2_132*>(self)->init(arg1, arg2, arg3, arg4);
    return self;
}

// ===========================================================================
// 0x0049D214（36 字节，/Os /hotpatch /arch:IA32）
// 7 参 cdecl 转发 wrapper（/Os 才保留 call 而不用尾跳）。
// ===========================================================================
//@witness func=0x0049D214 kind=cdecl
int __cdecl wrap_9d214_132(int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7) {
    return sub_4960cb_132(arg1, arg2, arg3, arg4, arg5, arg6, arg7);
}

// ===========================================================================
// 0x0049D238（36 字节，/Os /hotpatch /arch:IA32）
// 同型 7 参转发，目标换成 0x49617F。
// ===========================================================================
//@witness func=0x0049D238 kind=cdecl
int __cdecl wrap_9d238_132(int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7) {
    return sub_49617f_132(arg1, arg2, arg3, arg4, arg5, arg6, arg7);
}

// ===========================================================================
// 0x004A90B9（27 字节，/Os /hotpatch /arch:IA32）
// 4 参 cdecl 转发 wrapper。
// ===========================================================================
//@witness func=0x004A90B9 kind=cdecl
int __cdecl wrap_a90b9_132(int arg1, int arg2, int arg3, int arg4) {
    return sub_4a903d_132(arg1, arg2, arg3, arg4);
}

// ===========================================================================
// 0x004A3C51（66 字节，/O1 /hotpatch /arch:IA32）
// 稀疏 switch 返回四个全局之一的地址（6/22 共用 0x4D7A74）。
// ===========================================================================
//@witness func=0x004A3C51 kind=cdecl
int* __cdecl map_global_132(int kind) {
    switch (kind) {
    case 2:
        return &g_4d7a6c;
    case 6:
    case 22:
        return &g_4d7a74;
    case 15:
        return &g_4d7a78;
    case 21:
        return &g_4d7a70;
    default:
        return 0;
    }
}

// ===========================================================================
// 0x004A1802（66 字节，/O1 /hotpatch /arch:IA32）
// 闰年判定：4 的倍数且非 100 的倍数，或 (year+1900) 是 400 的倍数。
// ===========================================================================
//@witness func=0x004A1802 kind=cdecl
bool __cdecl is_leap_132(int year) {
    if (year % 4 == 0) {
        if (year % 100 != 0) return true;
    }
    if ((year + 1900) % 400 == 0) return true;
    return false;
}

// ===========================================================================
// 0x0049F08B（67 字节，/O1 /hotpatch /arch:IA32）
// 0x2D 项 (key,value) 表查找；否则 [0x13,0x24] 返回 13，d>14 返回 22，其余 8。
// ===========================================================================
//@witness func=0x0049F08B kind=cdecl
int __cdecl map_code_132(int code) {
    for (unsigned i = 0; i < 0x2d; i++) {
        if (code == g_tbl_4b15f8[i * 2]) return g_tbl_4b15f8[i * 2 + 1];
    }
    if ((unsigned)(code - 0x13) <= 0x11) return 13;
    unsigned d = (unsigned)(code - 0xbc);
    return d > 14 ? 22 : 8;
}

// ===========================================================================
// 0x004A7E30（51 字节，/O1 /hotpatch /arch:IA32）
// 空指针走 errno=0x16 + 0x49D79D 并返回 -1；否则转发到导入 f17c。
// ===========================================================================
//@witness func=0x004A7E30 kind=cdecl
int __cdecl fopen_err_132(void* p) {
    if (!p) {
        *sub_49f104_132() = 0x16;
        sub_49d79d_132();
        return -1;
    }
    return imp_4af17c_132(g_4d7a68, 0, p);
}

// ===========================================================================
// 0x004A4624（105 字节，/O1 /hotpatch /arch:IA32）
// 依次把 5 个指针字段与同型全局哨兵比较，不同则释放。
// ===========================================================================
//@witness func=0x004A4624 kind=cdecl
void __cdecl free_fields_132(void* raw) {
    SFree132* s = reinterpret_cast<SFree132*>(raw);
    if (!s) return;
    if (s->f0 != g_4c92d8) sub_49f051_132(reinterpret_cast<int>(s->f0));
    if (s->f4 != g_4c92dc) sub_49f051_132(reinterpret_cast<int>(s->f4));
    if (s->f8 != g_4c92e0) sub_49f051_132(reinterpret_cast<int>(s->f8));
    if (s->f30 != g_4c9308) sub_49f051_132(reinterpret_cast<int>(s->f30));
    if (s->f34 != g_4c930c) sub_49f051_132(reinterpret_cast<int>(s->f34));
}

// ===========================================================================
// 0x0049EFBE（11 字节，/O1 /hotpatch /arch:IA32）
// 2 参分配转发 thunk（带标准 prologue/pop ebp 的尾跳）。
// ===========================================================================
//@witness func=0x0049EFBE kind=cdecl
void* __cdecl thunk_efbe_132(int arg1, int arg2) {
    return sub_4a0c02_132(arg1, arg2);
}

// ===========================================================================
// 0x004A6C14（80 字节，/O1 /hotpatch /arch:IA32）
// 对 0x4B3BC0 的 (名字指针, 值) 表做二分查找，用 85 宽字符不区分大小写比较。
// ===========================================================================
//@witness func=0x004A6C14 kind=cdecl
int __cdecl bsearch_name_132(const unsigned short* key) {
    int lo = 0;
    int hi = 0xe3;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        int r = sub_4a8a32_132(key, (const unsigned short*)g_tbl_4b3bc0[mid * 2], 0x55);
        if (r == 0) return g_tbl_4b3bc0[mid * 2 + 1];
        if (r < 0) hi = mid - 1;
        else lo = mid + 1;
    }
    return -1;
}

// ===========================================================================
// 0x004A3A69（88 字节，/O1 /hotpatch /arch:IA32）
// 遍历 0x4D74D4 指向的以空结尾字符串数组：比较相等且 pos 处为 '=' 或 NUL
// 时返回下标；扫完返回 -元素个数。
// ===========================================================================
//@witness func=0x004A3A69 kind=cdecl
int __cdecl find_entry_132(const unsigned short* key, int pos) {
    int* base = g_4d74d4;
    int* q = base;
    if (*q) {
        for (;;) {
            int r = sub_4a7d03_132(key, (const unsigned short*)*q, pos);
            if (r == 0) {
                unsigned short ch = ((const unsigned short*)*q)[pos];
                if (ch == 0x3d || ch == 0) return (int)(q - base);
            }
            ++q;
            if (!*q) break;
        }
    }
    return -(int)(q - base);
}

// ===========================================================================
// 0x004A6BBE（86 字节，v141 /O1 /hotpatch /arch:IA32）
// 取索引对应 0x38 步长块 +0x28 字节的 0x40 位；-2 与越界走 errno=9。
// v141 与 v142 的唯一差异是 1 个字节（shr→sar），经 v141 交叉验证匹配。
// ===========================================================================
//@witness func=0x004A6BBE kind=cdecl
int __cdecl get_block_flag_132(int idx) {
    if (idx == -2) {
        *sub_49f104_132() = 9;
        return 0;
    }
    if (idx < 0 || (unsigned)idx >= g_4d7730) {
        *sub_49f104_132() = 9;
        sub_49d79d_132();
        return 0;
    }
    int hi = idx >> 6;
    int lo = idx & 0x3f;
    return *(unsigned char*)((char*)g_4d7530[hi] + lo * 0x38 + 0x28) & 0x40;
}

// ===========================================================================
// 0x004A11F3（49 字节，/O1 /hotpatch /arch:IA32）
// 读取 TEB->OS 信息版本字段；负值返回 1，否则询问 0x4A0E11 且只接受 1 → 0。
// ===========================================================================
//@witness func=0x004A11F3 kind=cdecl
int __cdecl probe_os_132() {
    int local = 0;
    int* info = *(int**)(__readfsdword(0x30) + 0x10);
    int r = 0;
    if (info[2] < 0) {
        r = 1;
    } else {
        sub_4a0e11_132(&local);
        if (local != 1) r = 1;
    }
    return r;
}

// ===========================================================================
// 0x004A0671（52 字节，/O1 /hotpatch /arch:IA32 /Oi）
// 若 off 非 0，则把 src 含 NUL 的整串复制到 src+off（strlen 内联依赖 /Oi）。
// ===========================================================================
//@witness func=0x004A0671 kind=cdecl
void __cdecl shift_copy_132(int, int, const char* src, int off) {
    if (off) {
        unsigned n = (unsigned)strlen(src) + 1;
        sub_492840_132(const_cast<char*>(src) + off, src, n);
    }
}

// ===========================================================================
// 0x004A3633（55 字节，/O1 /hotpatch /arch:IA32 /Oi）
// 跳过连续的非空宽字符串，返回双 NUL 终止之后的指针（wcslen 内联依赖 /Oi）。
// ===========================================================================
//@witness func=0x004A3633 kind=cdecl
wchar_t* __cdecl skip_multistring_132(wchar_t* p) {
    while (*p) p += wcslen(p) + 1;
    return p + 1;
}

// ===========================================================================
// 0x004A1546（85 字节，/O1 /hotpatch /arch:IA32）
// 清零 0x18 本地格式缓冲，转调 0x49D9A3；成功则把缓冲 +8 字段交给导入 f110，
// 若缓冲标志字节非 0 再释放同字段。返回导入结果或 0。
// ===========================================================================
//@witness func=0x004A1546 kind=cdecl
int __cdecl format_call_132(void* arg) {
    Fmt132 local;
    local.a = 0;
    local.b = 0;
    local.c = 0;
    local.d = 0;
    local.e = 0;
    local.flag = 0;
    int r = 0;
    if (sub_49d9a3_132(arg, &local, sub_495ea1_132()) == 0) r = imp_4af110_132(local.c);
    if (local.flag) sub_49f051_132(local.c);
    return r;
}

// ===========================================================================
// 0x0049D9C0（106 字节，/O1 /hotpatch /arch:IA32）
// 空参数直接返回 0x4A2480(0)；否则清零本地缓冲并转调 0x49D9A3，
// 失败返回 -1，成功返回 0x4A2480(缓冲+8 字段)，标志字节非 0 则释放。
// ===========================================================================
//@witness func=0x0049D9C0 kind=cdecl
int __cdecl parse_call_132(void* arg) {
    if (!arg) return sub_4a2480_132(0);
    Fmt132 local;
    local.a = 0;
    local.b = 0;
    local.c = 0;
    local.d = 0;
    local.e = 0;
    local.flag = 0;
    int r;
    if (sub_49d9a3_132(arg, &local, sub_495ea1_132()) != 0) r = -1;
    else r = sub_4a2480_132(local.c);
    if (local.flag) sub_49f051_132(local.c);
    return r;
}
