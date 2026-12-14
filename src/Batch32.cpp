#include "Batch32.hpp"

// 共享常量（.rdata 实测，与 Batch22/30 同）：
//   0x4BC81C =  3.1415927410125732f   (+PI)
//   0x4BC850 =  6.2831854820251465f   (2PI)
//   0x4BCA34 = -3.1415927410125732f   (-PI)
//
// ★ 为什么放 cpp 匿名 namespace：成员函数路径下 check_bytes.py 会再拼一次 hpp，
//   hpp 里的 constexpr 会和 prefix 提取的行重复定义（C2374）。
namespace {
constexpr float kPi = 3.1415927410125732f;
constexpr float kNegPi = -3.1415927410125732f;
constexpr float k2Pi = 6.2831854820251465f;
}  // namespace

// ===========================================================================
// 1. 大对象初始化（一堆常量赋值）
// ===========================================================================
//
// 原版字节（196 字节，thiscall，`ret`）：
//
// ```asm
// 83a1 14120000 fe         and  dword [ecx+0x1214], 0xFFFFFFFE
// 8d41 10                  lea  eax, [ecx+0x10]
// c700 00000000            mov  dword [eax], 0            ; field_10 = 0
// c741 18 ffffffff         mov  dword [ecx+0x18], -1
// c741 14 ffffffff         mov  dword [ecx+0x14], -1
// c781 24100000 ffffffff   mov  dword [ecx+0x1024], -1
// 8989 28100000            mov  dword [ecx+0x1028], ecx  ; = this
// c781 2c100000 00000000   mov  dword [ecx+0x102C], 0
// c781 5c100000 00000000   mov  dword [ecx+0x105C], 0
// ... (0x105C .. 0x11AC，步长 0x30，共 8 个)
// 8941 0c                  mov  dword [ecx+0xC], eax     ; field_c = &field_10
// c781 1c100000 00000000   mov  dword [ecx+0x101C], 0
// c781 20100000 00000000   mov  dword [ecx+0x1020], 0
// 8981 1c120000            mov  dword [ecx+0x121C], eax  ; field_121c = &field_10
// c781 20120000 00000000   mov  dword [ecx+0x1220], 0
// c781 24120000 00000000   mov  dword [ecx+0x1224], 0
// c781 28120000 00000000   mov  dword [ecx+0x1228], 0
// c3                       ret
// ```
//
// ★ 关键：**赋值顺序必须与目标完全一致**（乱序会改字节顺序）。
//   `field_1214` 先 `&= ~1`，然后 `p=&field_10; *p=0;`，然后 `field_18` 再 `field_14`，
//   再 0x1024 / 0x1028(this) / 0x102C，然后 0x105C..0x11AC 的 8 个，最后 field_c、
//   0x101C、0x1020、0x121C、0x1220、0x1224、0x1228。
//
// ★ 0x105C..0x11AC 那 8 个字段**步长 0x30**（不是紧挨着）→ 用 `int[7][0x0c]` + 1 个标量；
//   否则偏移全错（第一版就是错在这里，`and` 落到了 +0x10E0）。
//
//@witness func=0x00433A30 kind=thiscall
void BigInit::init() {
    field_1214 &= ~1u;
    int* const p = &field_10;
    *p = 0;
    field_18 = -1;
    field_14 = -1;
    field_1024 = -1;
    field_1028 = this;
    field_102c = 0;
    field_105c[0][0] = 0;
    field_105c[1][0] = 0;
    field_105c[2][0] = 0;
    field_105c[3][0] = 0;
    field_105c[4][0] = 0;
    field_105c[5][0] = 0;
    field_105c[6][0] = 0;
    field_11ac = 0;
    field_c = p;
    field_101c = 0;
    field_1020 = 0;
    field_121c = p;
    field_1220 = 0;
    field_1224 = 0;
    field_1228 = 0;
}

// ===========================================================================
// 2. 角度差归一化 + 写回 *out（142 字节）
// ===========================================================================
//
// ```asm
// 558bec                   push ebp / mov ebp,esp
// 8b450c                   mov  eax, [ebp+0xC]        ; in
// f30f1009                 movss xmm1, [ecx]          ; a = this->value
// f30f1025 1cc84b00        movss xmm4, [0x4BC81C]     ; +PI
// 0f28e9                   movaps xmm5, xmm1
// f30f1015 50c84b00        movss xmm2, [0x4BC850]     ; 2PI
// f30f1018                 movss xmm3, [eax]          ; b = *in
// f30f5ceb                 subss xmm5, xmm3           ; a - b
// 0f2fec                   comiss xmm5, xmm4
// 760a                     jbe  L1
// f30f58da                 addss xmm3, xmm2           ; b + 2PI
// f30f5ccb                 subss xmm1, xmm3           ; a - (b + 2PI)
// eb19                     jmp  L3
// L1:
// 0f28c3                   movaps xmm0, xmm3
// f30f5cc1                 subss xmm0, xmm1           ; b - a
// 0f2fc4                   comiss xmm0, xmm4
// 760a                     jbe  L2
// f30f5cda                 subss xmm3, xmm2           ; b - 2PI
// f30f5ccb                 subss xmm1, xmm3           ; a - (b - 2PI)
// eb03                     jmp  L3
// L2:
// 0f28cd                   movaps xmm1, xmm5          ; a - b
// L3:
// 33c9                     xor  ecx, ecx              ; n = 0
// ...（归一化循环，与 Batch30 同）
// 8b4508                   mov  eax, [ebp+8]          ; out
// f30f1108                 movss [eax], xmm1
// 5dc20800                 pop  ebp / ret 8
// ```
//
// 语义：先按「角度差」归一到 (-PI, PI]（与 `0x00441350` 同），
// 再做有界迭代归一化（`old=n; if (old>0x20) break`），最后写到 `*out`。
//
// 与 `0x00441350` 区别：后者直接返回（`__vectorcall` float）；
// 这个写 `*out`（`[ebp+8]`）、`in` 在 `[ebp+0xC]`、`ret 8` → 普通 thiscall 两参数。
//
//@witness func=0x00404A10 kind=thiscall
void AngleDiff::diff_store(float* out, float* in) {
    const float orig = value;
    const float b = *in;
    float a;
    if (orig - b > kPi) {
        a = orig - (b + k2Pi);
    } else if (b - orig > kPi) {
        a = orig - (b - k2Pi);
    } else {
        a = orig - b;
    }
    int n = 0;
    while (a > kPi) {
        const int old = n;
        a -= k2Pi;
        ++n;
        if (old > 0x20) {
            break;
        }
    }
    while (a < kNegPi) {
        const int old = n;
        a += k2Pi;
        ++n;
        if (old > 0x20) {
            break;
        }
    }
    *out = a;
}