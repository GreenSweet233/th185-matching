#include "Batch107.hpp"

// ===========================================================================
// Cls460::proc（0x00460740，89 字节，/O2）
// ===========================================================================
// 目标: mulss xmm1,[0x4bc904](128.0f); push ecx; mulss xmm2,[0x4bc904];
//       cvttss2si edx,xmm1; cvttss2si eax,xmm2; [ecx+0x62c]=edx; [ecx+0x630]=eax;
//       cvtdq2ps xmm0,edx; mulss xmm0,[0x4bc68c](0.0078125f); [ecx+0x620]=xmm0;
//       cvtdq2ps xmm0,eax; mulss ...; [ecx+0x624]=xmm0; call 0x4607a0; ret。
//       ★ 必须直接从成员字段回读 f62c/f630 做 cvtdq2ps（variant E），
//       用局部 ix/iy 写字段时 v142 交换 edx/eax 导致 DIFF。
//@witness func=0x00460740 kind=thiscall
void __vectorcall Cls460::proc(float unused, float a, float b) {
    (void)unused;
    f62c = (int)(a * 128.0f);
    f630 = (int)(b * 128.0f);
    f620 = (float)f62c * 0.0078125f;
    f624 = (float)f630 * 0.0078125f;
    helper((int)this);
}

// ===========================================================================
// Cls460::helper（0x004607a0，84 字节，/O2）
// ===========================================================================
// 目标: mov [ecx+0x754],1; lea eax,[ecx+0xb54]; mov [ecx+0x854],1; [0x954]=1;
//       [0xa54]=1; mov ecx,0xc; nop...; loop: mov [eax],1; lea eax,[eax+0x100];
//       sub ecx,1; jne loop; ret 4。★ 必须写成二维数组 grid[12][0x40] 的
//       `grid[i][0] = 1`（等价地址但 stride 0x100），循环计数才会是 0xc。
//@witness func=0x004607a0 kind=thiscall
void Cls460::helper(int arg) {
    (void)arg;
    f754 = 1;
    f854 = 1;
    f954 = 1;
    fa54 = 1;
    for (int i = 0; i < 12; i++) {
        grid[i][0] = 1;
    }
}