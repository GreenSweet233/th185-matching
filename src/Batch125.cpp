#include "Batch125.hpp"

// ===========================================================================
// 0x004A09CF / 0x004A09E3（各 20 字节，/O2 /hotpatch /arch:IA32）
// 临界区包装：Enter/LeaveCriticalSection((char*)p + 0x20)。
// ===========================================================================
//@witness func=0x004A09CF kind=cdecl
void __cdecl crit_enter_125(void* p) {
    EnterCriticalSection(static_cast<char*>(p) + 0x20);
}

//@witness func=0x004A09E3 kind=cdecl
void __cdecl crit_leave_125(void* p) {
    LeaveCriticalSection(static_cast<char*>(p) + 0x20);
}

// ===========================================================================
// 0x004A24EB / 0x004A2533（各 23 字节，/O1 /hotpatch /arch:IA32）
// 按步长 0x18 定位外部数组元素再进入/离开临界区；基址须经 extern 符号保留。
// ===========================================================================
//@witness func=0x004A24EB kind=cdecl
void __cdecl crit_enter_at_125(int n) {
    unsigned addr = (unsigned)g_arr_125 + (unsigned)n * 0x18u;
    EnterCriticalSection(reinterpret_cast<void*>(addr));
}

//@witness func=0x004A2533 kind=cdecl
void __cdecl crit_leave_at_125(int n) {
    unsigned addr = (unsigned)g_arr_125 + (unsigned)n * 0x18u;
    LeaveCriticalSection(reinterpret_cast<void*>(addr));
}

// ===========================================================================
// 0x004A43AA / 0x004A43CD（各 35 字节，/O1 /hotpatch /arch:IA32）
// 两级索引：idx>>6 查指针表，低 6 位 * 0x38 作块内偏移。
// ===========================================================================
//@witness func=0x004A43AA kind=cdecl
void __cdecl crit_enter_indexed_125(int idx) {
    void* p = static_cast<char*>(g_table_125[idx >> 6]) + (idx & 0x3f) * 0x38;
    EnterCriticalSection(p);
}

//@witness func=0x004A43CD kind=cdecl
void __cdecl crit_leave_indexed_125(int idx) {
    void* p = static_cast<char*>(g_table_125[idx >> 6]) + (idx & 0x3f) * 0x38;
    LeaveCriticalSection(p);
}

// ===========================================================================
// 0x00495A97（41 字节，/O1 /hotpatch /arch:IA32）
// char 栈顶回退一格；非零参不匹配时写 errno=0x16。
// ===========================================================================
//@witness func=0x00495A97 kind=thiscall
void StackChar125::pop_check(char c) {
    char* q = --p;
    if (c != 0 && *q != c) {
        *err_slot_125() = 0x16;
        notify_zero_125();
    }
}

// ===========================================================================
// 0x00495AC0（46 字节，/O1 /hotpatch /arch:IA32）
// 16 位栈顶回退一格（p = p - 1 生成 add eax,-2）。
// ===========================================================================
//@witness func=0x00495AC0 kind=thiscall
void StackWord125::pop_check(unsigned short c) {
    p = p - 1;
    if (c != 0 && *p != c) {
        *err_slot_125() = 0x16;
        notify_zero_125();
    }
}

// ===========================================================================
// 0x0049F0CE（35 字节，/O1 /hotpatch /arch:IA32）
// 写槽位->调用映射->把映射结果写 errno。
// ===========================================================================
//@witness func=0x0049F0CE kind=cdecl
void __cdecl set_slot_error_125(int code) {
    int* s = slot_49f0f1_125();
    *s = code;
    int r = map_49f08b_125(code);
    *err_slot_125() = r;
}

// ===========================================================================
// 0x004A2480（42 字节，/O1 /hotpatch /arch:IA32）
// CreateDirectoryW(path,0) 失败时映射 GetLastError 并返回 -1。
// ===========================================================================
//@witness func=0x004A2480 kind=cdecl
int __cdecl make_dir_125(const wchar_t* p) {
    if (!CreateDirectoryW(p, 0)) {
        seterr_49f0ce_125(GetLastError());
        return -1;
    }
    return 0;
}

// ===========================================================================
// 0x0049D5CA（39 字节，/O1 /hotpatch /arch:IA32）
// 取对象；校验通过返回对象，否则返回 0。
// ===========================================================================
//@witness func=0x0049D5CA kind=cdecl
void* __cdecl get_checked_125(int x) {
    void* p = get_4a1a47_125();
    if (!p) {
        return 0;
    }
    return chk_49d33b_125(p, x) ? 0 : p;
}

// ===========================================================================
// 0x004A71F9（34 字节，/O1 /hotpatch /arch:IA32）
// 比较 (x>>22)&0x300 与 (x>>14)&0x300；相等返回后者，否则 -1。
// 必须写 if(b==a) 才生成 cmp eax,ecx。
// ===========================================================================
//@witness func=0x004A71F9 kind=cdecl
unsigned __cdecl range_equal_125(unsigned x) {
    unsigned b = (x >> 14) & 0x300;
    unsigned a = (x >> 22) & 0x300;
    if (b == a) {
        return b;
    }
    return 0xffffffffu;
}

// ===========================================================================
// 0x0049FD2B（45 字节，/O2 /hotpatch /arch:IA32）
// 惰性初始化：已等于哨兵或对象 +0x350 命中掩码时跳过，否则刷新 *slot。
// ===========================================================================
//@witness func=0x0049FD2B kind=cdecl
void __cdecl lazy_init_a_125(void* obj, unsigned* slot) {
    if (*slot == g_val_4d752c_125) {
        return;
    }
    if (*(unsigned*)(static_cast<char*>(obj) + 0x350) & g_mask_4c9330_125) {
        return;
    }
    *slot = sub_4a4b95_125();
}

//@witness func=0x0049FD58 kind=cdecl
void __cdecl lazy_init_b_125(void* obj, unsigned* slot) {
    if (*slot == g_val_4d7a44_125) {
        return;
    }
    if (*(unsigned*)(static_cast<char*>(obj) + 0x350) & g_mask_4c9330_125) {
        return;
    }
    *slot = sub_4a32bd_125();
}

// ===========================================================================
// 0x004A7C50（23 字节，/O2 /hotpatch /arch:IA32）
// 3 参数转发，第 3 个补 0。
// ===========================================================================
//@witness func=0x004A7C50 kind=cdecl
int __cdecl wrap3_zero_125(int a, int b) {
    return sub_4a7c67_125(a, b, 0);
}

// ===========================================================================
// 0x00495F8F（31 字节，/O1 /hotpatch /arch:IA32）
// r = sub(n); *out = r; r!=0 返回 0，否则返回 12（sbb/and 无分支形式）。
// ===========================================================================
//@witness func=0x00495F8F kind=cdecl
int __cdecl store_or_12_125(int* out, int n) {
    int r = sub_49f003_125(n);
    *out = r;
    return r ? 0 : 12;
}

// ===========================================================================
// 0x004A53D6（31 字节，/O1 /hotpatch /arch:IA32）
// 清两个字段；写 errno=0x2A（and [mem],0 + or eax,-1）。
// ===========================================================================
//@witness func=0x004A53D6 kind=cdecl
int __cdecl clear_and_einval_125(unsigned* p) {
    p[0] = 0;
    p[1] = 0;
    *err_slot_125() = 0x2a;
    return -1;
}

// ===========================================================================
// 0x004A8D4C（29 字节，/O2 /hotpatch /arch:IA32）
// 依次调用两个 helper 写入 out[0]/out[1]，返回 0。
// ===========================================================================
//@witness func=0x004A8D4C kind=cdecl
int __cdecl fill_pair_125(int* out) {
    out[0] = sub_4a721b_125();
    out[1] = sub_4a729b_125();
    return 0;
}

// ===========================================================================
// 0x004A0E91（31 字节，/O1 /hotpatch /arch:IA32 /guard:cf）
// 取回调指针：空返回 1；否则直接返回回调返回值。CFG 双调用须 /guard:cf。
// ===========================================================================
//@witness func=0x004A0E91 kind=cdecl
int __cdecl run_if_present_125() {
    typedef int (__cdecl *Fn)();
    Fn p = reinterpret_cast<Fn>(sub_4a0c5f_125());
    if (p) {
        return p();
    }
    return 1;
}
