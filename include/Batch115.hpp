#pragma once

/**
 * 第 115 批：2 个 /O2 逐字节 MATCH 的函数（名字均为 inferred）。
 *
 * | 地址 | 长度 | 函数 |
 * |---|---:|---|---|
 * | 0x0041F9A0 | 116 | BlockInit115::init：两段 memset(0x80) + 清 7 个字段 |
 * | 0x0043FE00 | 106 | PathTable115::set_entry：按 index 写 a/b，并内联 strcpy 两次 |
 *
 * 关键：
 * - 0x41F9A0 两个 memset 缓冲区不连续（0x118 与 0x218，中间隔 0x80），
 *   写成连续数组会被 v142 合并成一次 0x100 的 memset，长度从 116 变 97。
 * - 0x43FE00 必须直接用 `entries[index].field` 形式（不要先取 `Entry* p = &entries[index]`），
 *   编译器才会用 `imul edi, index, 0x88; add edi, ecx; [edi+0x6380]` 的大位移形式；
 *   取局部指针会多一条 `add edi, 0x6380` 并缩短 10 字节。
 * - `strcpy` 走 <string.h> 的 MSVC intrinsic，被内联成两段字节复制循环。
 */

extern "C" void* __cdecl memset(void*, int, unsigned int);
extern "C" char* __cdecl strcpy(char*, const char*);

struct BlockInit115 {
    char unknown_0[0x118];
    char first[0x80];
    char gap[0x80];
    char second[0x80];
    int f298;
    int f29c;
    int f2a0;
    int f2a4;
    int f2a8;
    int f2ac;
    int f2b0;
    int f2b4;
    void init();
};

struct PathEntry115 {
    int id;
    int mode;
    char path_a[0x40];
    char path_b[0x40];
};

struct PathTable115 {
    char unknown_0[0x6380];
    PathEntry115 entries[1];
    void set_entry(int index, int id, int mode, const char* text);
};
