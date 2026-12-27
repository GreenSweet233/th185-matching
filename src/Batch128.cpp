#include "Batch128.hpp"

// ===========================================================================
// 0x004A0E11 / 0x004A0E51（各 64 字节，/O1 /hotpatch /arch:IA32 /guard:cf）
// 查 CFG 回调表（id 0x1C/0x1D）；有则 p(-6,arg)，否则返回 0xC0000225。
// 第 2/4 个实参地址相同，须用两个独立 extern 符号防止 /O1 合并成寄存器复用。
// ===========================================================================
//@witness func=0x004A0E11 kind=stdcall
int __stdcall lookup_cb_1c_128(int arg) {
    typedef int (__stdcall *Fn)(int, int);
    Fn p = reinterpret_cast<Fn>(sub_4a0d8e_128(0x1c, static_cast<void*>(g_e11_a),
                                             static_cast<void*>(g_e11_b),
                                             static_cast<void*>(g_e11_c)));
    if (p) {
        return p(-6, arg);
    }
    return static_cast<int>(0xc0000225u);
}

//@witness func=0x004A0E51 kind=stdcall
int __stdcall lookup_cb_1d_128(int arg) {
    typedef int (__stdcall *Fn)(int, int);
    Fn p = reinterpret_cast<Fn>(sub_4a0d8e_128(0x1d, static_cast<void*>(g_e51_a),
                                             static_cast<void*>(g_e51_b),
                                             static_cast<void*>(g_e51_c)));
    if (p) {
        return p(-6, arg);
    }
    return static_cast<int>(0xc0000225u);
}

// ===========================================================================
// 0x004A0F0D（63 字节，/O1 /hotpatch /arch:IA32 /guard:cf）
// id=3 回调 p(arg)；无回调则调用 imp_4af138() 并返回其结果。
// ===========================================================================
//@witness func=0x004A0F0D kind=stdcall
int __stdcall lookup_cb_03_128(int arg) {
    typedef int (__stdcall *Fn)(int);
    Fn p = reinterpret_cast<Fn>(sub_4a0d8e_128(3, reinterpret_cast<void*>(0x4b03fcu),
                                             reinterpret_cast<void*>(0x4b214cu),
                                             reinterpret_cast<void*>(0x4b2154u)));
    if (p) {
        return p(arg);
    }
    return imp_4af138_128();
}

// ===========================================================================
// 0x004A0F4C / 0x004A0F8B（各 63 字节，/O1 /hotpatch /arch:IA32 /guard:cf）
// id=4/5 回调 p(arg)；无回调则尾调导入函数（栈参数原样保留）。
// ===========================================================================
//@witness func=0x004A0F4C kind=stdcall
int __stdcall lookup_cb_04_128(int arg) {
    typedef int (__stdcall *Fn)(int);
    Fn p = reinterpret_cast<Fn>(sub_4a0d8e_128(4, reinterpret_cast<void*>(0x4b0410u),
                                             reinterpret_cast<void*>(0x4b2154u),
                                             reinterpret_cast<void*>(0x4b215cu)));
    if (p) {
        return p(arg);
    }
    return imp_4af12c_128(arg);
}

//@witness func=0x004A0F8B kind=stdcall
int __stdcall lookup_cb_05_128(int arg) {
    typedef int (__stdcall *Fn)(int);
    Fn p = reinterpret_cast<Fn>(sub_4a0d8e_128(5, reinterpret_cast<void*>(0x4b0420u),
                                             reinterpret_cast<void*>(0x4b215cu),
                                             reinterpret_cast<void*>(0x4b2164u)));
    if (p) {
        return p(arg);
    }
    return imp_4af134_128(arg);
}

// ===========================================================================
// 0x004A0FCA（66 字节，/O1 /hotpatch /arch:IA32 /guard:cf）
// id=6 回调 p(a,b)；无回调则尾调导入函数（2 个栈参数）。
// ===========================================================================
//@witness func=0x004A0FCA kind=stdcall
int __stdcall lookup_cb_06_128(int a, int b) {
    typedef int (__stdcall *Fn)(int, int);
    Fn p = reinterpret_cast<Fn>(sub_4a0d8e_128(6, reinterpret_cast<void*>(0x4b0434u),
                                             reinterpret_cast<void*>(0x4b2164u),
                                             reinterpret_cast<void*>(0x4b216cu)));
    if (p) {
        return p(a, b);
    }
    return imp_4af130_128(a, b);
}

// ===========================================================================
// 0x004A10E5（59 字节，/O1 /hotpatch /arch:IA32 /guard:cf）
// id=0x1A 回调 p(arg)；无回调返回 0。重复地址同样需独立符号。
// ===========================================================================
//@witness func=0x004A10E5 kind=stdcall
int __stdcall lookup_cb_1a_128(int arg) {
    typedef int (__stdcall *Fn)(int);
    Fn p = reinterpret_cast<Fn>(sub_4a0d8e_128(0x1a, static_cast<void*>(g_10e5_a),
                                             static_cast<void*>(g_10e5_b),
                                             static_cast<void*>(g_10e5_c)));
    if (p) {
        return p(arg);
    }
    return 0;
}

// ===========================================================================
// 0x0049ED46（61 字节，/O1 /hotpatch /arch:IA32）
// 仅接受 0x4000/0x8000/0x10000，经 _InterlockedExchange 写 0x4D7A7C 并返回 0；
// 其他值写 errno=0x16 后返回 0x16。
// ===========================================================================
//@witness func=0x0049ED46 kind=cdecl
int __cdecl set_net_mode_128(int x) {
    if (x != 0x4000 && x != 0x8000 && x != 0x10000) {
        *err_slot_128() = 0x16;
        notify_zero_128();
        return 0x16;
    }
    _InterlockedExchange(reinterpret_cast<long volatile*>(0x4d7a7c), x);
    return 0;
}
