#include "Batch147.hpp"

namespace {
struct State147 {
    char unknown_0[0x40];
    unsigned flags40;
};
}  // namespace

// ===========================================================================
// 0x00403090（29 字节，/O2 /GS- /Oy-）
// 当 +0x40 的低 4 位为 4 时，把 [0, 0xc) 的 12 字节搬移到 [0xc, 0x18)，
// 随后尾跳 0x402E10。12 字节拆为 movq xmm0 + mov eax + movq + mov。
// ===========================================================================
//@witness func=0x00403090 kind=fastcall
extern "C" void __fastcall copy_if_mode_403090(void* p) {
    State147* s = (State147*)p;
    if ((s->flags40 & 0xf) == 4) {
        unsigned v = *(unsigned*)((char*)s + 8);
        _mm_storel_epi64((__m128i*)((char*)s + 0xc),
                         _mm_loadl_epi64((const __m128i*)s));
        *(unsigned*)((char*)s + 0x14) = v;
    }
    fn_402e10_147(s);
}
