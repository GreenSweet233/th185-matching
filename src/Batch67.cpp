#include "Batch67.hpp"

// ===========================================================================
// U20 减法 step 变体（0x00409D80，119 字节，/O2）
// ===========================================================================
//@witness func=0x00409D80 kind=thiscall
void StepStateProbe67::advance(int delta) {
    unsigned index = selector;
    if (index >= 1) { selector = 0; index = 0; }
    float* speed = g_table_4b5820[index];
    int next = count;
    field0 = next;
    if (speed != 0) {
        float s = *speed;
        if (s > 0.99f) {
            if (s < 1.01f) { accum -= 1.0f; count = (int)accum; return; }
        }
        accum -= s * g_4bc774;
        count = (int)accum;
        return;
    }
    accum -= 1.0f;
    count = (int)accum;
}
