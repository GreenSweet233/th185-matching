#pragma once

/**
 * 第 80 批：全局门控后推进计时子对象（0x00409140，54B，/O2）。
 * g_4D7B08 存在且 +0x2A0 为 0、g_4D7AF4 存在且 +0x4F44 非 0、
 * 当前对象 +0x38 > 0 时，调用 +0x34 子对象的 advance，并把当前对象指针作为实参传下去。
 */

struct Sub80 {
    void advance(void* arg);
};

struct GlobalA80 {
    char unknown_0[0x2a0];
    int field2a0;
};

struct GlobalB80 {
    char unknown_0[0x4f44];
    int field4f44;
};

extern GlobalA80* g_4D7B08;
extern GlobalB80* g_4D7AF4;

struct Owner80 {
    char unknown_0[0x34];
    Sub80 sub;
    int field38;
    int trigger();
};
