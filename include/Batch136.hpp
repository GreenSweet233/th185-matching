#pragma once

// Batch136：2 个新匹配函数（外层对象 6 参初始化：12 字节三重块复制 + 内嵌对象初始化）。

// ---- 结构体 ----

// 0x00498E78 用的内嵌对象（尺寸 0x50，前 0x4C 为字段，尾部 4 字节补齐外层偏移）。
struct InnerA135 {
    int f0;
    int f4;
    int f8;
    int fc;
    int f10;
    unsigned short w14;
    unsigned char b16;
    unsigned char gap17;
    int f18;
    int f1c;
    int f20;
    unsigned char b24;
    char gap25[3];
    int f28;
    int arr[8];
    char tail[4];
    InnerA135* init(int a, int b, int c);
};

struct Triple135 {
    int x;
    int y;
    int z;
};

struct OuterA135 {
    int f0;
    int f4;
    Triple135 tr;
    int gap14;
    InnerA135 inner;
    int f68;
    int f6c;
    int f70;
    OuterA135* init(Triple135* src, int a, int b, int c, int d, int e);
};

// 0x00498EBC 用的内嵌对象（尺寸 0x38）。
struct InnerB135 {
    int f0;
    int f4;
    int f8;
    int fc;
    int f10;
    int f14;
    unsigned char b18;
    char gap19[7];
    int f20;
    int f24;
    int f28;
    unsigned char b2c;
    char gap2d[3];
    int f30;
    int f34;
    InnerB135* init(int a, int b, int c);
};

struct TripleB135 {
    int x;
    int y;
    int z;
};

struct OuterB135 {
    int f0;
    int f4;
    TripleB135 tr;
    int gap14;
    InnerB135 inner;
    int f50;
    int f54;
    int f58;
    OuterB135* init(TripleB135* src, int a, int b, int c, int d, int e);
};
