#include "Batch129.hpp"

// ===========================================================================
// 0x0049C085（66 字节，/O1 /hotpatch /arch:IA32）
// kind==2/3 尾调 t2/t3；kind==4 用 bool ok=chk() 保存返回值，
// ok 为真且 f40!=9 && flag2e==0 时 ++f70；其余 false。
// ===========================================================================
//@witness func=0x0049C085 kind=thiscall
bool Eval129A::run() {
    switch (kind) {
    case 2:
        return t2();
    case 3:
        return t3();
    case 4: {
        bool ok = chk();
        if (ok && f40 != 9 && flag2e == 0) {
            ++f70;
        }
        return ok;
    }
    default:
        return false;
    }
}

// ===========================================================================
// 0x0049C0C7（66 字节，/O1 /hotpatch /arch:IA32）
// 同型：kind==4 检查 f48/flag30 并 ++f58。
// ===========================================================================
//@witness func=0x0049C0C7 kind=thiscall
bool Eval129B::run() {
    switch (kind) {
    case 2:
        return t2();
    case 3:
        return t3();
    case 4: {
        bool ok = chk();
        if (ok && f48 != 9 && flag30 == 0) {
            ++f58;
        }
        return ok;
    }
    default:
        return false;
    }
}

// ===========================================================================
// 0x00495F50（63 字节，/O1 /hotpatch /arch:IA32）
// 先 clear()，再以 (&f08, n*2, this) 调 0x495F8F；
// 成功清 f0c/flag 并返回 r，失败置 flag=1、f0c=n、返回 0。
// ===========================================================================
//@witness func=0x00495F50 kind=thiscall
int Slot129::f(int n) {
    clear();
    int r = sub_495f8f_129(&f08, n + n, reinterpret_cast<int>(this));
    if (r) {
        f0c = 0;
        flag = 0;
        return r;
    }
    flag = 1;
    f0c = n;
    return 0;
}

// ===========================================================================
// 0x004A51F0（64 字节，/O1 /hotpatch /arch:IA32）
// 调 0x4A8BA5(&v, a, b, c)；r<=4 时把 v 钳到 <=0xFFFF（超限写 0xFFFD）
// 并写入 *out（out 可为空）；返回 r。
// ===========================================================================
//@witness func=0x004A51F0 kind=cdecl
unsigned __cdecl lookup_clamped_129(unsigned short* out, unsigned a, unsigned b, unsigned c) {
    unsigned v;
    unsigned r = sub_4a8ba5_129(&v, a, b, c);
    if (r <= 4) {
        if (v > 0xffff) {
            v = 0xfffd;
        }
        if (out) {
            *out = static_cast<unsigned short>(v);
        }
    }
    return r;
}
