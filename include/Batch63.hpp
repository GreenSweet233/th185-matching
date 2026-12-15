#pragma once

/**
 * 第 63 批：U20 四个 step 函数转 MATCH（| 地址 | 长度 | 形态 | flags | 逐字节 MATCH）。
 *
 * | 地址 | 长度 | 形态 | flags |
 * |---|---:|---|---|
 * | `0x004057C0` | 104 | 成员 step(int 未用)：selector 钳位→查表→按 0.99/1.01 决定 +=1 或 +=s | /O2 |
 * | `0x00402B80` | 100 | 同上，无参数（ret），同一份源码 | /O2 |
 * | `0x00402B20` | 81 | __vectorcall(未用 float, float value)：value 与 speed 相乘后累积 | /O2 |
 * | `0x00458740` | 99 | 成员 step(int delta)：value=-(float)delta，其余同 402B20 | /O2 |
 *
 * U20 关窍：
 * - selector 用 **unsigned**，比较才是 `jb 72`（int 会给 jl 7c）；
 * - 正常路径必须写 `if (speed != 0) { float s=*speed; if(s>0.99f){ if(s<1.01f) inc; } normal; return; }`
 *   这样的 normal-first 嵌套，才得到目标 `je +2e` 到末尾 increment 的布局；
 * - 对 4057C0/402B80，**count 字段必须是 `volatile int`**，才能让最后 store 顺序变为目标：
 *   `movss [ecx+8],xmm0` 先、`mov [ecx+4],eax` 后（非 volatile 会反序）。
 * - 对 402B20/458740 的乘法路径用普通 `int count` 即 MATCH（它们没有 increment 尾部块）。
 * - 458740 的 value 必须写 `(float)(-delta)`（先对 int 取负再转 float）才得到目标 `neg eax; movd; cvtdq2ps`；
 *   写 `-(float)delta` 会被编成 `cvtdq2ps + xorps sign`（多 3 字节）。
 */

extern float* g_table_4b5820[];

struct StepStateProbe63 {
    int field0;
    volatile int count;
    float accum;
    unsigned selector;
    void advance(int delta);
};

struct StepStateProbe63B {
    int field0;
    volatile int count;
    float accum;
    unsigned selector;
    void advance();
};

struct StepStateProbe63C {
    int field0;
    int count;
    float accum;
    unsigned selector;
    void __vectorcall advance(float first, float value);
};

struct StepStateProbe63D {
    int field0;
    int count;
    float accum;
    unsigned selector;
    void advance(int delta);
};
