#include "Batch161.hpp"

// ===========================================================================
// 0x0046FAE0（74 字节，v143 /MT /O2 /GS- /Oy-）
// 与 0x00470FD0 逐字节相同的行尾跳过循环：先跳过非 \n/\r 字符，再跳过连续
// \n/\r；两个循环都受 remaining 剩余计数约束，返回最终指针。
// ===========================================================================
//@witness func=0x0046FAE0 kind=free
char* __fastcall skip_line_46fae0_161(char* p, int* remaining) {
    for (; *p != '\n' && *p != '\r'; ) { if (*remaining == 0) break; p++; (*remaining)--; }
    if (*remaining == 0) return p;
    for (; *p == '\n' || *p == '\r'; ) { if (*remaining == 0) return p; p++; (*remaining)--; }
    return p;
}
