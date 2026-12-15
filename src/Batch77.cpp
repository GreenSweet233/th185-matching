#include "Batch77.hpp"

namespace {
struct DosHeader77 {
    unsigned short magic;
    char unknown_2[0x3a];
    unsigned int peOffset;
};
struct PeHeader77 {
    unsigned int signature;
    char unknown_4[0x14];
    unsigned short optionalMagic;
    char unknown_5[0x74 - 0x1a];
    unsigned int rvaCount;
    char unknown_6[0xe8 - 0x78];
    unsigned int directorySize;
};
}

// ===========================================================================
// PE 头检查 A（0x004903BC，66 字节，/O2）
// ===========================================================================
//@witness func=0x004903BC kind=free
bool check_pe_4903bc() {
    unsigned char* base = (unsigned char*)g_4af1ac(0);
    if (!base) return false;
    DosHeader77* dos = (DosHeader77*)base;
    if (dos->magic != kMzMagic) return false;
    PeHeader77* pe = (PeHeader77*)(base + dos->peOffset);
    if (pe->signature != kPeSignature) return false;
    if (pe->optionalMagic != kPe32Magic) return false;
    if (pe->rvaCount <= kMinRvaCount) return false;
    return pe->directorySize != 0;
}

// ===========================================================================
// PE 头检查 B（0x0049DE3A，67 字节，/O2）
// ===========================================================================
//@witness func=0x0049DE3A kind=free
bool check_pe_49de3a() {
    unsigned char* base = (unsigned char*)g_4af1ac(0);
    if (!base) return false;
    DosHeader77* dos = (DosHeader77*)base;
    if (dos->magic != kMzMagic) return false;
    PeHeader77* pe = (PeHeader77*)(base + dos->peOffset);
    if (pe->signature != kPeSignature) return false;
    if (pe->optionalMagic != kPe32Magic) return false;
    if (pe->rvaCount <= kMinRvaCount) return false;
    if (pe->directorySize != 0) return true;
    return false;
}
