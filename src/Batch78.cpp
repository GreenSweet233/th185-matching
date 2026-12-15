#include "Batch78.hpp"

namespace {
constexpr unsigned char kInitialKey = 0x77;
constexpr unsigned char kInitialStep = 7;
constexpr unsigned char kStepIncrement = 0x10;

struct Record78 {
    int id;
    char data[0x700];
};
}

extern "C" Record78 g_4D7C70[];

// ===========================================================================
// 字符串 XOR 解密（0x00471080，44 字节，/O2）
// ===========================================================================
//@witness func=0x00471080 kind=free
char* __fastcall decrypt_string_471080(const char* src) {
    char* out = g_57A2A0;
    unsigned char key = kInitialKey;
    unsigned char step = kInitialStep;
    for (;;) {
        *out = *src ^ key;
        key += step;
        step += kStepIncrement;
        ++src;
        if (!*out++) break;
    }
    return g_57A2A0;
}

// ===========================================================================
// 记录索引字符串解密（0x004710F0，87 字节，/O2）
// ===========================================================================
//@witness func=0x004710F0 kind=free
char* __fastcall decrypt_record_4710f0(int index, int a, int b) {
    if (g_4D7C70[index].id == index) {
        const char* src = g_4D7D74 + index * 0x704 + (b + a * 3) * 0x100;
        char* out = g_57A2A0;
        unsigned char key = kInitialKey;
        unsigned char step = kInitialStep;
        for (;;) {
            *out = *src ^ key;
            key += step;
            step += kStepIncrement;
            ++src;
            if (!*out++) break;
        }
        return g_57A2A0;
    }
    return 0;
}
