#include "Batch78.hpp"

namespace {
constexpr unsigned char kInitialKey = 0x77;
constexpr unsigned char kInitialStep = 7;
constexpr unsigned char kStepIncrement = 0x10;
}

// ===========================================================================
// 字符串 XOR 解密（0x00471080，44 字节，/O2）
// ===========================================================================
//@witness func=0x00471080 kind=free
char* __fastcall decrypt_string_471080(const char* src) {
    char* out = g_57A2A0;
    unsigned char key = kInitialKey;
    unsigned char step = kInitialStep;
    do {
        *out = *src ^ key;
        key += step;
        step += kStepIncrement;
        ++src;
    } while (*out++);
    return g_57A2A0;
}
