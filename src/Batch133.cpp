#include "Batch133.hpp"
#include <intrin.h>
#include <string.h>

namespace {
struct O6fd {
    void method(int arg2, int* out);
};
}

// ===========================================================================
// 0x0049376E（60 字节，/O1 /hotpatch /arch:IA32）
// 成员构造：先调 initBase()，写入 6 个参数（首参解引用进 +0x448，其余进
// +0/+4/+8/+0x10/+0x14），返回 this；6 栈参由 ret 0x18 清理。
// ===========================================================================
//@witness func=0x0049376E kind=thiscall
S76e* S76e::init(int* p, int arg2, int arg3, int arg4, int arg5, int arg6) {
    initBase();
    f448 = *p;
    f0 = arg2;
    f4 = arg3;
    f8 = arg5;
    f10 = arg4;
    f14 = arg6;
    return this;
}

// ===========================================================================
// 0x004936FD（44 字节，/O1 /hotpatch /arch:IA32）
// 最多 count 次调用 obj->method(arg2, out)；out 变为 -1 即提前结束。
// ===========================================================================
//@witness func=0x004936FD kind=cdecl
void __cdecl each_6fd_133(void* obj, int arg2, int count, int* out) {
    int i = 0;
    if (count <= 0) return;
    for (; i < count; ++i) {
        reinterpret_cast<O6fd*>(obj)->method(arg2, out);
        if (*out == -1) return;
    }
}

// ===========================================================================
// 0x004935DE（30 字节，/O1 /hotpatch /arch:IA32）
// 先读 off 再取基地址；off 为 0 时返回 base + this，否则 base + off。
// ===========================================================================
//@witness func=0x004935DE kind=thiscall
char* S5de::get() {
    int o = off;
    char* p = base();
    if (o == 0) return p + (int)this;
    return p + o;
}

// ===========================================================================
// 0x004914BA（60 字节，/O1 /Oi）
// 指针相同返回 0，否则比较从 +5 开始的两个字符串（strcmp 内联依赖 /Oi）。
// ===========================================================================
//@witness func=0x004914BA kind=cdecl
int __cdecl cmp_skip5_133(const char* a, const char* b) {
    if (a == b) return 0;
    return strcmp(a + 5, b + 5);
}

// ===========================================================================
// 0x00492160（74 字节，/O1）
// 检查异常记录（C++ EH magic 0xE06D7363、version 3、三种 catchable 类型、
// +0x1C 为 0）后设置线程状态 +0x20=1 并返回 1，否则返回 0。
// ===========================================================================
//@witness func=0x00492160 kind=cdecl
int __cdecl check_eh_record_133(int** pp) {
    int* er = *pp;
    if (er[0] != 0xe06d7363) return 0;
    if (er[4] != 3) return 0;
    if (er[5] != 0x19930520 && er[5] != 0x19930521 && er[5] != 0x19930522) return 0;
    if (er[7] != 0) return 0;
    int* p = sub_491512_133();
    p[8] = 1;
    return 1;
}

// ===========================================================================
// 0x0049D7AD（52 字节，/O1）
// 若系统支持 fastfail（特性 0x17）则 __fastfail(5)；否则走 0x49D5F1 报告
// 0xC0000417 并转调两个导入（后者消费前者的返回值）。
// ===========================================================================
//@witness func=0x0049D7AD kind=cdecl
void __cdecl fastfail_133() {
    if (imp_4af168_133(0x17)) {
        __fastfail(5);
    }
    unsigned int code = 0xc0000417u;
    sub_49d5f1_133(2, code, 1);
    imp_4af16c_133(imp_4af19c_133(code));
}
