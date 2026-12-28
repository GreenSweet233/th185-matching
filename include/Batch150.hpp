#pragma once

// Batch150：1 个新匹配函数（U29：0x00473650 的 24 字节基类/派生类构造链）。

struct CtorMsgPairX {
    const char* text;
    int count;
};

struct CtorTextBaseX {
    CtorMsgPairX msg;
    CtorTextBaseX();
};

struct CtorTextObjectX : CtorTextBaseX {
    virtual void vmethod();
    CtorTextObjectX();
};

// 基类构造函数在头文件中给出（派生类构造函数 /O2 内联它）。
CtorTextBaseX::CtorTextBaseX() : msg() { msg.text = "bad array new length"; }
