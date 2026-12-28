#pragma once

// Batch148：1 个新匹配函数（位图测试成员，/O1 /hotpatch /arch:IA32）。

struct BitMap148 {
    char unknown_00[0x10];
    unsigned char* get();
    bool test(unsigned short i);
};
