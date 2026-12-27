#include "Batch144.hpp"

namespace {
struct ReadHelper144A {
    int __thiscall get();
};
struct ReadHelper144B {
    unsigned short __thiscall get();
};
}  // namespace

// ===========================================================================
// 0x0049C109 / 0x0049C151（各 72 字节，/O1 /hotpatch /arch:IA32）
// v==1 时先执行 init()，再按 h.get() 的 1/2 分派到 put1/put2，
// 其余类型返回 false。
// ===========================================================================
//@witness func=0x0049C109 kind=thiscall
bool Obj144A::set(int v) {
    if (v == 1) {
        init();
    }
    switch (h.get()) {
    case 1:
        return put1(v, 0);
    case 2:
        return put2(v, 0);
    default:
        return false;
    }
}

//@witness func=0x0049C151 kind=thiscall
bool Obj144B::set(int v) {
    if (v == 1) {
        init();
    }
    switch (h.get()) {
    case 1:
        return put1(v, 0);
    case 2:
        return put2(v, 0);
    default:
        return false;
    }
}

// ===========================================================================
// 0x00498C54 / 0x00498C83（各 47 字节，/O1 /hotpatch /arch:IA32）
// 循环取类型直到 -1 / 0xFFFF，或直到转换函数返回 0；返回最后取到的类型。
// ===========================================================================
//@witness func=0x00498C54 kind=cdecl
extern "C" int __cdecl read_typed_144a(ReadHelper144A* o, void* out) {
    int t;
    do {
        t = o->get();
        if (t == -1) {
            break;
        }
    } while (sub_495b24_144((unsigned char)t, 8, out) != 0);
    return t;
}

//@witness func=0x00498C83 kind=cdecl
extern "C" unsigned short __cdecl read_typed_144b(ReadHelper144B* o) {
    unsigned short t;
    do {
        t = o->get();
        if (t == 0xffff) {
            break;
        }
    } while (sub_4a1248_144(t, 8) != 0);
    return t;
}
