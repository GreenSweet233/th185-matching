#include "Batch126.hpp"

// ===========================================================================
// 0x00496218 / 0x00496239 / 0x0049625A / 0x0049627B（各 33 字节，/O1 /hotpatch /arch:IA32）
// 构造栈上 {int value; bool flag} 临时对象并转发；后两地址调用另一 helper。
// ===========================================================================
//@witness func=0x00496218 kind=cdecl
void __cdecl wrap_temp0a_126(int a, int b) {
    struct TempPair { int v; bool f; };
    TempPair p;
    p.v = b;
    p.f = false;
    sub_4997ea_126(a, &p);
}

//@witness func=0x00496239 kind=cdecl
void __cdecl wrap_temp1a_126(int a, int b) {
    struct TempPair { int v; bool f; };
    TempPair p;
    p.v = b;
    p.f = true;
    sub_4997ea_126(a, &p);
}

//@witness func=0x0049625A kind=cdecl
void __cdecl wrap_temp0b_126(int a, int b) {
    struct TempPair { int v; bool f; };
    TempPair p;
    p.v = b;
    p.f = false;
    sub_49b4be_126(a, &p);
}

//@witness func=0x0049627B kind=cdecl
void __cdecl wrap_temp1b_126(int a, int b) {
    struct TempPair { int v; bool f; };
    TempPair p;
    p.v = b;
    p.f = true;
    sub_49b4be_126(a, &p);
}

// ===========================================================================
// 0x004A1224（36 字节，/O1 /hotpatch /arch:IA32）
// 取对象，复制 +0x4C 到局部，刷新后解引用首字段返回。
// ===========================================================================
//@witness func=0x004A1224 kind=cdecl
int __cdecl lazy_field0_126() {
    char* o = static_cast<char*>(get_49fad9_126());
    void* p = *reinterpret_cast<void**>(o + 0x4c);
    init_49fd2b_126(o, reinterpret_cast<unsigned*>(&p));
    return *reinterpret_cast<int*>(p);
}

// ===========================================================================
// 0x004A4501（37 字节，/O1 /hotpatch /arch:IA32）
// 同型，返回刷新后指针 +8 处字段。
// ===========================================================================
//@witness func=0x004A4501 kind=cdecl
int __cdecl lazy_field8_126() {
    char* o = static_cast<char*>(get_49fad9_126());
    void* p = *reinterpret_cast<void**>(o + 0x4c);
    init_49fd2b_126(o, reinterpret_cast<unsigned*>(&p));
    int* q = static_cast<int*>(p);
    return q[2];
}

// ===========================================================================
// 0x004A2C81（39 字节，/O1 /hotpatch /arch:IA32）
// 清 f14 若置位，写 errno=0x22，清零 f0c/f14 并返回 0x22。
// ===========================================================================
//@witness func=0x004A2C81 kind=thiscall
int ErrorFlag126::fail(int x) {
    if (f14) {
        f14 = 0;
    }
    *err_slot_126() = 0x22;
    int r = 0x22;
    f0c = 0;
    f14 = 0;
    return r;
}

// ===========================================================================
// 0x004A3C93（40 字节，/O1 /hotpatch /arch:IA32）
// 全局计数 * 12 为表尾，按步长 12 查 +4 处 key。
// ===========================================================================
//@witness func=0x004A3C93 kind=cdecl
char* __cdecl find_entry_126(int key, char* begin) {
    char* end = begin + g_count_126 * 12;
    for (char* p = begin; p != end; p += 12) {
        if (reinterpret_cast<int*>(p)[1] == key) {
            return p;
        }
    }
    return 0;
}

// ===========================================================================
// 0x004A3BBC（49 字节，/O1 /hotpatch /arch:IA32 /guard:cf）
// 从 end 反向到 begin（步长 8），调用每项 +4 处非空函数指针（参数 0）。
// ===========================================================================
//@witness func=0x004A3BBC kind=cdecl
bool __cdecl run_hooks_126(char* begin, char* end) {
    if (begin == end) {
        return true;
    }
    for (char* p = end; p != begin; p -= 8) {
        int (__cdecl *fn)(int) = *reinterpret_cast<int (__cdecl **)(int)>(p - 4);
        if (fn) {
            fn(0);
        }
    }
    return true;
}

// ===========================================================================
// 0x0049CD75（38 字节，/O2 /hotpatch /arch:IA32）
// 位图置位：p[idx>>3] |= 1 << (idx&7)。idx 必须是独立局部变量。
// ===========================================================================
//@witness func=0x0049CD75 kind=thiscall
void BitMap126::set(unsigned short i) {
    unsigned idx = i;
    unsigned char* p = get();
    p[idx >> 3] |= static_cast<unsigned char>(1u << (idx & 7));
}
