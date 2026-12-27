#include "Batch130.hpp"

// ===========================================================================
// 0x0049C109（72 字节，/O1 /hotpatch /arch:IA32）
// mode==1 时先 preA()；对 +0x18 子对象 evalA() 做 switch：1→ha1(mode,0)，
// 2→ha2(mode,0)，其余 false。必须用 switch 才生成 sub eax,1 链。
// ===========================================================================
//@witness func=0x0049C109 kind=thiscall
bool Switch130::stepA(int mode) {
    if (mode == 1) {
        preA();
    }
    switch (sub.evalA()) {
    case 1:
        return ha1(mode, 0);
    case 2:
        return ha2(mode, 0);
    default:
        return false;
    }
}

// ===========================================================================
// 0x0049C151（72 字节，/O1 /hotpatch /arch:IA32）
// 同型 B：preB / evalB / hb1 / hb2。
// ===========================================================================
//@witness func=0x0049C151 kind=thiscall
bool Switch130::stepB(int mode) {
    if (mode == 1) {
        preB();
    }
    switch (sub.evalB()) {
    case 1:
        return hb1(mode, 0);
    case 2:
        return hb2(mode, 0);
    default:
        return false;
    }
}

// ===========================================================================
// 0x004A100C（75 字节，/O1 /hotpatch /arch:IA32 /guard:cf）
// id=0x12 的 3 参 stdcall CFG 包装：回调 p(a,b,c)；无回调则尾调 2 参导入。
// ===========================================================================
//@witness func=0x004A100C kind=stdcall
int __stdcall lookup_cb_12_130(int a, int b, int c) {
    typedef int (__stdcall *Fn)(int, int, int);
    Fn p = reinterpret_cast<Fn>(sub_4a0d8e_130(0x12, reinterpret_cast<void*>(0x4b0448u),
                                              reinterpret_cast<void*>(0x4b216cu),
                                              reinterpret_cast<void*>(0x4b2174u)));
    if (p) {
        return p(a, b, c);
    }
    return imp_4af1b4_130(a, b);
}

// ===========================================================================
// 0x004A0EB0（93 字节，/O1 /hotpatch /arch:IA32 /guard:cf）
// 9 参 stdcall CFG 包装：有回调则 p(arg1..arg9)；否则
// sub_4arg10b4(arg1, 0, arg2, arg3, arg4, arg5, arg6) 后把结果交给导入 f0f0。
// 目标调用点按 7 个栈参数编译（callee 清 28 字节），故 helper 也声明为 7 参
// stdcall 才能让编译器不插 add esp。
// ===========================================================================
//@witness func=0x004A0EB0 kind=stdcall
int __stdcall dispatch9_a_130(int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9) {
    typedef int (__stdcall *Fn)(int, int, int, int, int, int, int, int, int);
    Fn p = reinterpret_cast<Fn>(get_4a0c79_130());
    if (p) {
        return p(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    int r = sub_4a10b4_130(arg1, 0, arg2, arg3, arg4, arg5, arg6);
    return imp_4af0f0_130(r);
}

// ===========================================================================
// 0x004A1057（93 字节，/O1 /hotpatch /arch:IA32 /guard:cf）
// 同型 B：getter 换 0x4A0C93，导入换 0x4AF0EC。
// ===========================================================================
//@witness func=0x004A1057 kind=stdcall
int __stdcall dispatch9_b_130(int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9) {
    typedef int (__stdcall *Fn)(int, int, int, int, int, int, int, int, int);
    Fn p = reinterpret_cast<Fn>(get_4a0c93_130());
    if (p) {
        return p(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    int r = sub_4a10b4_130(arg1, 0, arg2, arg3, arg4, arg5, arg6);
    return imp_4af0ec_130(r);
}
