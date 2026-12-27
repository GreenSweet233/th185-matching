#pragma once

// Batch119：3 个 8bff hotpatch 族成员函数（49CF42 + 49C21B/49C240）。

struct RingState119 {
    int start;   ///< +0x00
    int end;     ///< +0x04
    int index;   ///< +0x08

    int step_back(int mode);
};

struct PairEntry119 {
    char gap_00_10[0x10];
    int key_a;              ///< +0x10
    int key_b;              ///< +0x14
    unsigned char* flag;    ///< +0x18

    bool equals(int x, int y);
};
