#pragma once

// Batch146：1 个新匹配（流写入/缓冲满计数 0x00494502）。

struct Stream146 {
    unsigned char* ptr;
    unsigned char* end;
    unsigned char* cur;
    unsigned char flag;
};

struct Holder146 {
    Stream146* stream;
    unsigned char push(unsigned char ch, int* count);
};
