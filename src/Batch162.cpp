#include "Batch162.hpp"

// ---------------------------------------------------------------------------
// 形状 E3：双输出指针的极坐标缩放（ZUN_ASM_SINCOSMUL_PTRS，fsincos）
// 0x0047FD20（39 字节）/MT /O2 /GS- /Oy-：
//   mov [ebp-8], edx / mov [ebp-4], ecx / mov eax,[ebp-4] / fld angle / fsincos /
//   fmul radius / fstp [eax] / fmul radius / mov eax,[ebp-8] / fstp [eax] / ret 8
// 与 th16/src/ZunAsm.h 的 ZUN_ASM_SINCOSMUL_PTRS 逐指令同源。
// ---------------------------------------------------------------------------
//@witness func=0x0047FD20 kind=thiscall
void __fastcall PolarDst2::scale(float* out_y, float angle, float radius) {
    float* out_x = reinterpret_cast<float*>(this);
    ZUN_ASM_SINCOSMUL_PTRS(out_x, out_y, angle, radius);
}
