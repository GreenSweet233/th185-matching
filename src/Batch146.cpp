#include "Batch146.hpp"

namespace {

// 宏展开保证每次访问都重新加载 Holder146::stream，生成目标中重复的
// `mov eax,[edx]` 重载序列（AGENTS.md §0.2 代码生成规则 4）。
// 实参用 this 而非局部 VarDecl，避免 G5 局部改名扰动与宏实参失配。
#define STREAM146(h) ((h)->stream)

}  // namespace

// ===========================================================================
// 0x00494502（66 字节，/O1 /hotpatch /arch:IA32）
// 流未满时写入一字节并推进 ptr/cur 且递增 count；满时按 flag 决定
// count 递增或置 -1，并返回 flag 字节值。
// ===========================================================================
//@witness func=0x00494502 kind=thiscall
unsigned char Holder146::push(unsigned char ch, int* count) {
    if (STREAM146(this)->cur == STREAM146(this)->end) {
        if (STREAM146(this)->flag) {
            ++*count;
        } else {
            *count = -1;
        }
        return STREAM146(this)->flag;
    }
    ++*count;
    ++STREAM146(this)->cur;
    *STREAM146(this)->ptr = ch;
    ++STREAM146(this)->ptr;
    return 1;
}
