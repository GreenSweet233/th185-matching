#pragma once

/**
 * 第 67 批：U20 家族新的减法 step 变体（0x00409D80，119B，/O2）。
 *
 * 结构布局与 Batch63 相同：field0=0, count=4, accum=8, selector=0xc。
 * 流程：selector>=1 钳位→查表→if(speed) { s=*speed;
 *   if (s>0.99f && s<1.01f) accum-=1.0f; else accum -= s * g_4bc774; }
 *   else accum-=1.0f; 两种路径都 count=(int)accum; return。
 *
 * g_4bc774 是 .rdata 里的 float 1.0f，必须用 extern 变量让编译器生成
 * `mulss xmm1,[0x4bc774]`；直接写 1.0f 会被折叠（111B）。
 */

extern float* g_table_4b5820[];
extern float g_4bc774;

struct StepStateProbe67 {
    int field0;
    int count;
    float accum;
    unsigned selector;
    void advance(int delta);
};
