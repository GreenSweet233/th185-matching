#include "Batch63.hpp"

// ===========================================================================
// 1. selector 查表步进（0x004057C0，104 字节，/O2）
// ===========================================================================
//
// 8b410c 83f801 7209 ...        selector >= 1 ? selector=0, index=0
// 8b1485 [table]                speed = g_table_4b5820[index]
// 8b4104 8901                   next=count; field0=next
// 85d2 742e                     if (!speed) goto increment
// movss xmm1,[edx]; comiss xmm1,[0.99]; jbe normal
// movss xmm0,[1.01]; comiss xmm0,xmm1; ja increment
// normal: addss xmm1,[ecx+8]; cvttss2si eax,xmm1; store accum+count; ret
// increment: movss xmm0,[ecx+8]; inc eax; addss xmm0,[1.0]; store accum; store count; ret
//
//@witness func=0x004057C0 kind=thiscall
void StepStateProbe63::advance(int delta) {
    unsigned index = selector;
    if (index >= 1) { selector = 0; index = 0; }
    float* speed = g_table_4b5820[index];
    int next = count;
    field0 = next;
    if (speed != 0) {
        float s = *speed;
        if (s > 0.99f) {
            if (s < 1.01f) { accum += 1.0f; count = next + 1; return; }
        }
        accum += s; count = (int)accum; return;
    }
    accum += 1.0f; count = next + 1;
}

// ===========================================================================
// 2. 同一 step 的无参数版本（0x00402B80，100 字节，/O2）
// ===========================================================================
//@witness func=0x00402B80 kind=thiscall
void StepStateProbe63B::advance() {
    unsigned index = selector;
    if (index >= 1) { selector = 0; index = 0; }
    float* speed = g_table_4b5820[index];
    int next = count;
    field0 = next;
    if (speed != 0) {
        float s = *speed;
        if (s > 0.99f) {
            if (s < 1.01f) { accum += 1.0f; count = next + 1; return; }
        }
        accum += s; count = (int)accum; return;
    }
    accum += 1.0f; count = next + 1;
}

// ===========================================================================
// 3. __vectorcall 乘法步进（0x00402B20，81 字节，/O2）
// ===========================================================================
// first 是占 xmm0 的未用 float（目标只用 xmm1 作为 value）；this 在 ecx。
//@witness func=0x00402B20 kind=thiscall
void __vectorcall StepStateProbe63C::advance(float first, float value) {
    unsigned index = selector;
    if (index >= 1) { selector = 0; index = 0; }
    float* speed = g_table_4b5820[index];
    int next = count;
    field0 = next;
    if (speed != 0) {
        float s = *speed;
        if (s > 0.99f) {
            if (s < 1.01f) { accum += value; count = (int)accum; return; }
        }
        value *= s;
    }
    accum += value; count = (int)accum;
}

// ===========================================================================
// 4. 负 delta 的乘法步进（0x00458740，99 字节，/O2）
// ===========================================================================
// value=(float)(-delta) 必须让 int 先取负 → neg eax; movd; cvtdq2ps。
//@witness func=0x00458740 kind=thiscall
void StepStateProbe63D::advance(int delta) {
    float value = (float)(-delta);
    unsigned index = selector;
    if (index >= 1) { selector = 0; index = 0; }
    float* speed = g_table_4b5820[index];
    int next = count;
    field0 = next;
    if (speed != 0) {
        float s = *speed;
        if (s > 0.99f) {
            if (s < 1.01f) { accum += value; count = (int)accum; return; }
        }
        value *= s;
    }
    accum += value; count = (int)accum;
}
