#pragma once

// Batch117：8bff hotpatch 序言族的新匹配（v142 /hotpatch /arch:IA32）。
//
// 2026-12-27：发现 `/hotpatch` 仅在配合 `/arch:IA32` 时输出 `8bff`（只加
// `/hotpatch` 是 `6690`），且 `/O1` 下 MSVC 的若干字段初始化顺序与目标一致。

struct HolderFn117 {
    void takeByte(unsigned char value);
    void takeWord(unsigned short value);
    void sendPair(int first, int second);
};

struct HolderPair117 {
    int first;
    int second;
};

struct HolderByte117 {
    HolderFn117* engine;
    unsigned char* bytePtr;
    HolderPair117* pair;

    void runByte();
};

struct HolderWord117 {
    HolderFn117* engine;
    unsigned short* wordPtr;
    HolderPair117* pair;

    void runWord();
};

// 0x00498E16 / 0x00498E47（各 49 字节，/O1）：字段初始化 + 可选置字节。
struct InitObj117 {
    int a[8];

    InitObj117* init(int x, int y, int z, unsigned char* flag);
};

// 0x0049F117 / 0x0049F132（各 27 字节）：写节点两字段并可选回写 *c。
void set_node117(int* a, int b, int* c);

// 5 个全局 setter（各 15 字节，8bff 序言）：写入不同固定地址。
void set_4d73b0(int value);
void set_4d73b4(int value);
void set_4d73bc(int value);
void set_4d74f8(int value);
void set_4d74fc(int value);

// 0x0049DD81（19 字节）：异常码谓词（返回 int，带 xor eax 前置）。
int is_msvc_exception117(unsigned code);
