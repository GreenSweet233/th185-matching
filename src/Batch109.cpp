#include "Batch109.hpp"

// ===========================================================================
// StepCounterA4::advance（0x00441160，101 字节，/O2）
// ===========================================================================
// 目标: push ebx; push esi; push edi; mov edi,ecx; mov ebx,[edi+0xa4];
//       lea esi,[ebx+1]; cmp esi,0x3e7; jle ...; [edi+0xa4]=0x3e7; pop edi/esi/ebx; ret 4;
//       test esi,esi; jns ...; [edi+0xa4]=0; ...; 100分桶回绕段：
//       mov eax,0x51eb851f; mov ecx,esi; imul esi; sar edx,5; ...; sub ecx,eax;
//       cmp ecx,0x63; cmovne esi,ebx; inc esi; mov [edi+0xa4],esi; pop edi/esi/ebx; ret 4。
//@witness func=0x00441160 kind=thiscall
void StepCounterA4::advance(int unused) {
    int current = count;
    int next = current + 1;
    if (next > 999) {
        count = 999;
        return;
    }
    if (next < 0) {
        count = 0;
        return;
    }
    next = ((next % 100) != 99) ? current : next;
    count = ++next;
}