#include "Batch141Rev5.hpp"

namespace {
struct NtHeaders48F71F {
    unsigned int signature;
    unsigned short machine;
    unsigned short numSections;
    int timestamp;
    int ptrSymbols;
    int numSymbols;
    unsigned short sizeOptional;
};

struct Section48F71F {
    char name[8];
    unsigned int virtualSize;
    unsigned int virtualAddress;
    unsigned int sizeRaw;
    unsigned int ptrRaw;
    unsigned int ptrReloc;
    unsigned int ptrLine;
    unsigned short nReloc;
    unsigned short nLine;
    unsigned int chars;
};
}  // namespace

// ===========================================================================
// 0x0049007F（5 字节，默认 /O2）
// 单参 cdecl 尾调薄封装：直接 jmp 0x49337F。
// ===========================================================================
//@witness func=0x0049007F kind=cdecl
void tail_thunk_49007f_141rev5(void* p){sub_49337f_141rev5(p);}

// ===========================================================================
// 0x0048F71F（68 字节，/O1）
// PE 节表查找：base + [base+0x3C] 取 NT 头，按 SizeOfOptionalHeader
// 定位节表，按 NumberOfSections*0x28 遍历，返回包含 RVA 的节头指针。
// ===========================================================================
//@witness func=0x0048F71F kind=cdecl
extern "C" void* __cdecl find_pe_section_48f71f_141rev5(unsigned char* base, unsigned int rva) {
    NtHeaders48F71F* nt = (NtHeaders48F71F*)(base + *(int*)(base + 0x3c));
    Section48F71F* sec = (Section48F71F*)((unsigned char*)nt + 0x18 + nt->sizeOptional);
    Section48F71F* end = (Section48F71F*)((unsigned char*)sec + nt->numSections * sizeof(Section48F71F));
    for (; sec != end; ++sec) {
        if (rva >= sec->virtualAddress && rva < sec->virtualAddress + sec->virtualSize) return sec;
    }
    return 0;
}
