#include "Batch141.hpp"

namespace {
struct Setup141 {
    int ptr;
    int val;
    int f8;
};
}  // namespace

// ===========================================================================
// 0x0048F6BB（24 字节，/O1 /arch:IA32）
// 清零 val/f8 后经 volatile 写入 val 以保留零值存储，再写 vptr 并返回 this。
// ===========================================================================
//@witness func=0x0048F6BB kind=fastcall
extern "C" Setup141* __fastcall init_setup_141(Setup141* self) {
    self->val = 0;
    self->f8 = 0;
    *(volatile int*)&self->val = (int)0x4af8a4;
    self->ptr = (int)0x4af89c;
    return self;
}

// ===========================================================================
// 0x00498CB2 / 0x00498CE6（各 52 字节，/O1 /hotpatch /arch:IA32）
// 游标 +4 后回读栈槽 [idx-4]；空则写 errno=0x16 返回 false，否则写 1 个 int。
// ===========================================================================
//@witness func=0x00498CB2 kind=thiscall
bool Stack141A::read(int* value) {
    int idx = pos += 4;
    int* dst = *(int**)((char*)idx - 4);
    if (!dst) {
        *sub_49f104_141() = 0x16;
        sub_49d79d_141();
        return false;
    }
    dst[0] = *value;
    return true;
}

//@witness func=0x00498CE6 kind=thiscall
bool Stack141B::read(int* value) {
    int idx = pos += 4;
    int* dst = *(int**)((char*)idx - 4);
    if (!dst) {
        *sub_49f104_141() = 0x16;
        sub_49d79d_141();
        return false;
    }
    dst[0] = *value;
    return true;
}

// ===========================================================================
// 0x00498D1A / 0x00498D54（各 58 字节，/O1 /hotpatch /arch:IA32）
// 同型，写 2 个 int（64 位槽）。
// ===========================================================================
//@witness func=0x00498D1A kind=thiscall
bool Stack141A::read2(int* value) {
    int idx = pos += 4;
    int* dst = *(int**)((char*)idx - 4);
    if (!dst) {
        *sub_49f104_141() = 0x16;
        sub_49d79d_141();
        return false;
    }
    dst[0] = *value;
    dst[1] = value[1];
    return true;
}

//@witness func=0x00498D54 kind=thiscall
bool Stack141B::read2(int* value) {
    int idx = pos += 4;
    int* dst = *(int**)((char*)idx - 4);
    if (!dst) {
        *sub_49f104_141() = 0x16;
        sub_49d79d_141();
        return false;
    }
    dst[0] = *value;
    dst[1] = value[1];
    return true;
}

// ===========================================================================
// 0x0049B564（57 字节，/O1 /hotpatch /arch:IA32）
// ptr 为空时 calloc(0x2000,1) → thiscall init(&p) → free(p) → 返回 ptr。
// ===========================================================================
//@witness func=0x0049B564 kind=thiscall
void* Obj141B564::ensure() {
    if (ptr) {
        return ptr;
    }
    void* p = sub_4a0c02_141(0x2000, 1);
    ((Helper141B564*)this)->init(&p);
    sub_49f051_141(p);
    return ptr;
}

// ===========================================================================
// 0x00495F14（60 字节，/O1 /hotpatch /arch:IA32）
// 刷新后按校验结果写 f0c/f14：成功返回校验值并清零，失败置 f14=1、f0c=value。
// ===========================================================================
//@witness func=0x00495F14 kind=thiscall
int Obj1415F14::assign(int value) {
    sub_495ee0_141();
    int r = sub_495f8f_141(&f8, value, this);
    if (r) {
        f0c = 0;
        f14 = 0;
        return r;
    }
    f14 = 1;
    f0c = value;
    return 0;
}

// ===========================================================================
// 0x004AA9E2（47 字节，/O1 /hotpatch /arch:IA32）
// mode==1 写 errno=0x21；mode∈{2,3} 写 errno=0x22；其余不写。
// ===========================================================================
//@witness func=0x004AA9E2 kind=cdecl
void __cdecl check_mode_141(int mode) {
    if (mode != 1 && (unsigned)(mode - 2) <= 1) {
        *sub_49f104_141() = 0x22;
        return;
    }
    if (mode == 1) {
        *sub_49f104_141() = 0x21;
    }
}

// ===========================================================================
// 0x0049D138 / 0x0049D1A6（各 110 字节，/O1 /hotpatch /arch:IA32）
// 游标 +4 回读栈槽；按 this+0x18 的类型取 1/2/4/8 写 1/2/4/8 字节。
// ===========================================================================
//@witness func=0x0049D138 kind=thiscall
bool Typed141A::write(int arg0, int arg1) {
    int idx = pos += 4;
    int* dst = *(int**)((char*)idx - 4);
    if (!dst) {
        *sub_49f104_141() = 0x16;
        sub_49d79d_141();
        return false;
    }
    switch (((Helper141D*)((char*)this + 0x18))->get()) {
    case 1:
        *(char*)dst = (char)arg0;
        break;
    case 2:
        *(short*)dst = (short)arg0;
        break;
    case 4:
        dst[0] = arg0;
        break;
    case 8:
        dst[0] = arg0;
        dst[1] = arg1;
        break;
    default:
        return false;
    }
    return true;
}

//@witness func=0x0049D1A6 kind=thiscall
bool Typed141B::write(int arg0, int arg1) {
    int idx = pos += 4;
    int* dst = *(int**)((char*)idx - 4);
    if (!dst) {
        *sub_49f104_141() = 0x16;
        sub_49d79d_141();
        return false;
    }
    switch (((Helper141D*)((char*)this + 0x18))->get()) {
    case 1:
        *(char*)dst = (char)arg0;
        break;
    case 2:
        *(short*)dst = (short)arg0;
        break;
    case 4:
        dst[0] = arg0;
        break;
    case 8:
        dst[0] = arg0;
        dst[1] = arg1;
        break;
    default:
        return false;
    }
    return true;
}
