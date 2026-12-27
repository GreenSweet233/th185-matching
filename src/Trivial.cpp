#include "Trivial.hpp"

#include <xmmintrin.h>

// ---------------------------------------------------------------------------
// 形状 A：返回 this（`8bc1c3`）
//
// 2 个二进制函数共享：0x00404AA0、0x00417AF0。
// 一个源码实现对上多个地址 —— 这是「同一段源码在多个类里实例化」的典型。
// ---------------------------------------------------------------------------
//@witness func=0x00404AA0+0x00417AF0 kind=thiscall
ObjReturnThis* ObjReturnThis::self() { return this; }

// ---------------------------------------------------------------------------
// 形状 B：空函数（`c3`）
//
// 13 个二进制函数共享。0x00404C20 有 11 个调用方。
// ---------------------------------------------------------------------------
//@witness func=0x00404C20+0x00441640+0x00448100+0x0045CA20+0x004717D0+0x00473800+0x00478740+0x0047A210+0x0048AFA0+0x0048C910+0x0048C920+0x00490592+0x00490595 kind=thiscall
void ObjEmpty::noop() {}

// ---------------------------------------------------------------------------
// 形状 C：读首字段（`8b01c3`）
//
// 2 个：0x0041FA20（7 个调用方）、0x00433B40（4 个调用方）。
// ---------------------------------------------------------------------------
//@witness func=0x0041FA20+0x00433B40 kind=thiscall
int ObjFirstInt::get_00() { return f_00; }

// ---------------------------------------------------------------------------
// 形状 D：读首字段为 float（`f30f1001c3`）
//
// 2 个：0x00404B60、0x00441610。返回 __m128 才走 XMM0。
// ---------------------------------------------------------------------------
//@witness func=0x00404B60+0x00441610 kind=thiscall
__m128 __fastcall ObjFirstFloat::load(ObjFirstFloat* self) {
    return _mm_load_ss(&self->f_00);
}

// ---------------------------------------------------------------------------
// 形状 F：返回 0（`33c0c3`）
//
// 4 个：0x004903B9 / 0x00490553 / 0x0049055C / 0x0049055F。
// ---------------------------------------------------------------------------
//@witness func=0x004903B9+0x00490553+0x0049055C+0x0049055F kind=cdecl
int return_zero() { return 0; }

// ---------------------------------------------------------------------------
// 形状 G：12 字节聚合拷贝（`movq` + `mov`）
//
// 3 个：0x00405830 / 0x00417730 / 0x00441650。
//
// ★ 这是线性代码，没有循环。
//   我第一版写成 `for (i=0;i<12;++i) dst[i]=src[i];`，
//   G3 立刻报 loop_count_mismatch（源码 1 个循环 vs 二进制 0 条回边）。
//   编译器即使展开，源码结构仍与二进制不对齐。改成整体赋值。
// ---------------------------------------------------------------------------
//@witness func=0x00405830+0x00417730+0x00441650 kind=thiscall
void ObjVec3::copy_from(const Vec3Raw* source) { f_00 = *source; }

// ---------------------------------------------------------------------------
// 形状 H：写首字段（`mov [ecx],eax; ret 4`）
//
// 3 个：0x00406720 / 0x00433BC0 / 0x00433C80。
// ---------------------------------------------------------------------------
//@witness func=0x00406720+0x00433BC0+0x00433C80 kind=thiscall
void ObjFirstIntSetter::set_00(int value) { f_00 = value; }

// ---------------------------------------------------------------------------
// 形状 E：极坐标 → Vec2（圆）
//
// 19 个函数共享 fsincos 形状（17 个二参圆 + 2 个三参椭圆）。语义经 unicorn
// 实测确认：x = cos(angle)*radius，y = sin(angle)*radius。
//
// 原版用 ZUN 自己的内联 x87 汇编（fsincos，d9fb）；与 TH16 的
// ZUN_ASM_SINCOSMUL 宏同源（th16/src/ZunAsm.h）。纯 C++ 的 sin/cos 不会
// 生成 fsincos（evidence/P9-fsincos-definitive.json），所以走 ZunAsm185.hpp。
// ---------------------------------------------------------------------------
//@witness func=0x00404B70+0x00405A70+0x00406290+0x00407E10+0x00417B00+0x004299D0+0x004305B0+0x00430720+0x00441670+0x0044CDA0+0x004587B0+0x00463DF0+0x00467150+0x0047FFE0+0x00485B20+0x00486080+0x0048F370 kind=stdcall
void ObjPolar::set_circle(float angle, float radius) {
    ObjPolar* dst = this;
    ZUN_ASM_SINCOSMUL(dst, angle, radius);
}

// ---------------------------------------------------------------------------
// 形状 E2：极坐标 → Vec2，x/y 用不同 length（椭圆）
//
// 2 个：0x00417750 / 0x00441580。`ret 0xC` = 3 个参数。
// ---------------------------------------------------------------------------
//@witness func=0x00417750+0x00441580 kind=stdcall
void ObjPolar::set_scaled(float angle, float radius_x, float radius_y) {
    ObjPolar* dst = this;
    ZUN_ASM_SINCOSMUL_XY(dst, angle, radius_x, radius_y);
}

// ---------------------------------------------------------------------------
// 形状 I：指针编码（rotl + xor cookie）
//
// 5 个：0x0049DC88 / 0x0049E757 / 0x0049E776 / 0x0049EB13 / 0x0049EBF3。
//
// 字节匹配形态（/MT /O1 /GS- /Oy- /hotpatch /arch:IA32）：
//   - volatile 重读 cookie 两次：首载用 eax（a1），末尾直接 xor eax,[cookie]；
//   - s = 32 - (cookie & 31) 的移位写法让 v142 生成目标的手写 shift 序列
//     6a20 59 2bc8 d3c8，而不是 _rotr 的 mov ecx,0x20 版本；
//   - /hotpatch 在 /arch:IA32 下给出 8bff（mov edi,edi）两字节序言。
// ---------------------------------------------------------------------------
//@witness func=0x0049DC88+0x0049E757+0x0049E776+0x0049EB13+0x0049EBF3 kind=cdecl
unsigned encode_value(unsigned value) {
    unsigned cookie = *reinterpret_cast<volatile unsigned*>(0x004C8A4Cu);
    unsigned shift = 32u - (cookie & 0x1Fu);
    return ((value >> shift) | (value << (32u - shift))) ^
           *reinterpret_cast<volatile unsigned*>(0x004C8A4Cu);
}

// ---------------------------------------------------------------------------
// 返回常量地址（0x00404BD0）
// ---------------------------------------------------------------------------
//@witness func=0x00404BD0 kind=cdecl
void* return_579C68() { return reinterpret_cast<void*>(0x00579C68u); }

// ---------------------------------------------------------------------------
// `and dword [ecx+0x40], 0xFFFFFFF0; ret`（0x00429AB0）
// ---------------------------------------------------------------------------
//@witness func=0x00429AB0 kind=thiscall
void ObjFlags40::clear_low_nibble() { f_40 &= 0xFFFFFFF0u; }
