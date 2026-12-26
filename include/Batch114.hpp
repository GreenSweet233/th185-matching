#pragma once

#include "Batch105.hpp"

/**
 * 第 114 批：3 个 /O2 逐字节 MATCH 的函数（名字均为 inferred）。
 *
 * | 地址 | 长度 | 函数 |
 * |---|---:|---|---|
 * | 0x0048AE90 | 44 | RegistrySlot114::get：查表/默认槽 + 尾调 insert |
 * | 0x0049BA58 | 55 | TimerByte114::tick：64 位时间自增，上限检查，失败返回 char 0 |
 * | 0x0049BA8F | 63 | TimerWord114::tick：同型，返回 unsigned short，0xffff 归零 |
 * | 0x004339C0 | 101 | Holder114::init：写 vtable、调用 Owner105::reset、清 8 个槽 value |
 *
 * 关键：P1 只比对当前函数并屏蔽调用重定位，被调函数（0x48a4a0 / 0x406220 /
 * 0x49bace / 0x49bae4 / 0x433870 等）无需先匹配，只需给出正确签名。
 * （0x49BACE / 0x49BAE4 / 0x49BC66 已在 Batch44/13/26 匹配，本批不重复声明。）
 */

struct RegistryNode114 {
    void* insert(int arg);
};

struct RegistryManager114 {
    RegistryNode114* find(int id);
    char unknown_0[0xe4];
    RegistryNode114 default_node;
};

extern RegistryManager114* g_529e88;

struct RegistrySlot114 {
    int id;
    void* get(int arg);
};

struct TimerIntTarget114 {
    int helper();
};

struct TimerByte114 {
    TimerIntTarget114* target;
    int unknown_0;
    unsigned long long limit;
    unsigned long long current;
    char tick();
};

struct TimerShortTarget114 {
    unsigned short helper();
};

struct TimerWord114 {
    TimerShortTarget114* target;
    int unknown_0;
    unsigned long long limit;
    unsigned long long current;
    unsigned short tick();
};

extern char g_vtbl_4b8f64;

struct Holder114 {
    void* vtbl;
    char unknown_0[0xc];
    Owner105 owner;
    Holder114* init();
};
