#include "Batch30.hpp"

// 共享常量（.rdata 实测），与 Batch22 同：
//   0x4BC81C =  3.1415927410125732f   (+PI)
//   0x4BC850 =  6.2831854820251465f   (2PI)
//   0x4BCA34 = -3.1415927410125732f   (-PI)
//
// ★ 为什么放 cpp 匿名 namespace 而不是 hpp：
//   `check_bytes.py` 对成员函数会把整个 hpp 再拼一次，hpp 里的 `constexpr`
//   会和 prefix 里提取的 `constexpr` 行重复定义（C2374）。
namespace {
constexpr float kPi = 3.1415927410125732f;
constexpr float kNegPi = -3.1415927410125732f;
constexpr float k2Pi = 6.2831854820251465f;
}  // namespace

// ===========================================================================
// 1. 角度归一化 —— 写回外部指针（普通 thiscall）
// ===========================================================================
//
// 原版字节（95 字节）：
//
// ```asm
// 558bec                  push ebp / mov ebp,esp
// 8b450c                  mov  eax, [ebp+0xC]        ; in
// f30f1015 1cc84b00       movss xmm2, [0x4BC81C]     ; +PI
// f30f100d 50c84b00       movss xmm1, [0x4BC850]     ; 2PI
// f30f1000                movss xmm0, [eax]          ; *in
// f30f5801                addss xmm0, [ecx]          ; + this->value
// 33c9                    xor  ecx, ecx              ; n = 0
// 0f2fc2                  comiss xmm0, xmm2
// 7611                    jbe  done1
// loop1:
// 8bc1                    mov  eax, ecx              ; old = n
// f30f5cc1                subss xmm0, xmm1
// 41                      inc  ecx
// 83f820                  cmp  eax, 0x20
// 7f05                    jg   done1
// 0f2fc2                  comiss xmm0, xmm2
// 77ef                    ja   loop1
// done1:
// f30f1015 34ca4b00       movss xmm2, [0x4BCA34]     ; -PI
// 0f2fd0                  comiss xmm2, xmm0
// 7611                    jbe  done2
// loop2:
// 8bc1                    mov  eax, ecx
// f30f58c1                addss xmm0, xmm1
// 41                      inc  ecx
// 83f820                  cmp  eax, 0x20
// 7f05                    jg   done2
// 0f2fd0                  comiss xmm2, xmm0
// 77ef                    ja   loop2
// done2:
// 8b4508                  mov  eax, [ebp+8]          ; out
// f30f1100                movss [eax], xmm0
// 5dc20800                pop  ebp / ret 8
// ```
//
// 语义：`*out = normalize(*in + this->value)`，归一化到 (-PI, PI]。
//
// 参数：`out` 在 `[ebp+8]`、`in` 在 `[ebp+0xC]`；`ret 8` → thiscall 两参数。
//
// ★ 声明顺序：`float a = ...` 必须在 `int n = 0;` **之前**，
//   否则计数器落到 edx（而非目标用的 ecx）。
//
//@witness func=0x00463D30 kind=thiscall
void AngleOut::store_normalized(float* out, float* in) {
    float a = *in + value;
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

// ===========================================================================
// 2. 角度归一化 —— 加/乘 + 写回外部指针（__vectorcall）
// ===========================================================================
//
// ## 0x004049B0（92 字节）—— 加法版
//
// ```asm
// 558bec                  push ebp / mov ebp,esp
// f30f5811                addss xmm2, [ecx]          ; ★ in 在 xmm2，+ this->value
// f30f100d 1cc84b00       movss xmm1, [0x4BC81C]     ; +PI
// 33c9                    xor  ecx, ecx              ; n = 0
// f30f1005 50c84b00       movss xmm0, [0x4BC850]     ; 2PI
// 0f2fd1                  comiss xmm2, xmm1
// 7613                    jbe  done1
// loop1:
// 8bc1                    mov  eax, ecx
// f30f5cd0                subss xmm2, xmm0
// 41                      inc  ecx
// 83f820                  cmp  eax, 0x20
// 7f05                    jg   done1
// 0f2fd1                  comiss xmm2, xmm1
// 77ef                    ja   loop1
// done1:
// ...（第二段同 0x00463D30）
// 8b4508                  mov  eax, [ebp+8]          ; out
// f30f1110                movss [eax], xmm2
// 5dc20400                pop  ebp / ret 4
// ```
//
// ## 0x004670D0（92 字节）—— 乘法版
//
// 同结构，只把 `addss xmm2, [ecx]` 换成 `mulss xmm2, [ecx]`。
//
// ## ★★ 签名为何是 3 个 float + 1 个 int + 1 个指针
//
// `__vectorcall` 的寄存器分配（x86）：
//   - 整数参数：`ecx`、`edx`，再往后**栈**
//   - 向量参数：`xmm0`..`xmm5`
//
// 目标里：
//   - `in` 在 `xmm2` → 前面必须有 2 个未用的 float 参数（占 xmm0/xmm1）
//   - `out` 在 `[ebp+8]` + `ret 4` → 只有一个栈参数
//   - `this` 占 `ecx`，所以 `edx` 必须被另一个整数参数占掉，`out` 才落到栈上
//
// 因此签名形如：
//   `(float unused0, float unused1, float in, int unused, float* out)`
//
// ★★ 声明顺序：`float a = ...` 必须在 `int n = 0;` 之前（同 0x00463D30）。
//
//@witness func=0x004049B0 kind=thiscall
void __vectorcall AngleOut::store_add_normalized(float u0, float u1, float in, int x, float* out) {
    (void)u0;
    (void)u1;
    (void)x;
    float a = in + value;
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

//@witness func=0x004670D0 kind=thiscall
void __vectorcall AngleOut::store_mul_normalized(float u0, float u1, float in, int x, float* out) {
    (void)u0;
    (void)u1;
    (void)x;
    float a = in * value;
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