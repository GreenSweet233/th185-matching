#include "Batch106.hpp"

namespace {
constexpr float kPi106 = 3.1415927410125732f;
constexpr float kTwoPi106 = 6.2831854820251465f;
constexpr float kNegPi106 = -3.1415927410125732f;
}  // namespace

// ===========================================================================
// AngleBox106::normalize（0x00441280，136 字节，/O2）
// ===========================================================================
// 目标: 两次角度归一化共享三个 .rdata 常量 0x4bc81c(+PI)/0x4bc850(2PI)/0x4bca34(-PI)，
// 4 个回边循环：第一轮用 edx 计数、第二轮用 ecx 计数，各自 `const int old = n; ... ++n;
// if (old > 0x20) break;`；最后 `movss [esi+0x28],xmm1; pop esi; ret`。
//@witness func=0x00441280 kind=thiscall
void __vectorcall AngleBox106::normalize(float unused, float in) {
    (void)unused;
    int n = 0;
    float a = in;
    for (; a > kPi106; ) {
        const int old = n;
        a -= kTwoPi106;
        ++n;
        if (old > 0x20) { break; }
    }
    for (; a < kNegPi106; ) {
        const int old = n;
        a += kTwoPi106;
        ++n;
        if (old > 0x20) { break; }
    }
    int m = 0;
    for (; a > kPi106; ) {
        const int old = m;
        a -= kTwoPi106;
        ++m;
        if (old > 0x20) { break; }
    }
    for (; a < kNegPi106; ) {
        const int old = m;
        a += kTwoPi106;
        ++m;
        if (old > 0x20) { break; }
    }
    field28 = a;
}