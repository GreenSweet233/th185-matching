#include "Batch122.hpp"

// 0x00496038（33 字节，/O1 /hotpatch /arch:IA32）：构造 0x7ff0000000000001 | sign<<63。
// 直接用 64 位 bits 整体赋值才生成 cdq / shld 序列；分段写高位是 31 字节 DIFF。
//@witness func=0x00496038 kind=cdecl
void pack_double_nan122(unsigned char sign, unsigned int* out) {
    unsigned __int64 bits = 0x7ff0000000000001ULL | ((unsigned __int64)sign << 63);
    out[0] = (unsigned int)bits;
    out[1] = (unsigned int)(bits >> 32);
}

// 0x00496059（48 字节，/O1 /hotpatch /arch:IA32）：float 位打包。
// out 指针在第 5 个参数位置（[ebp+0x18]），第 4 个参数未使用。
//@witness func=0x00496059 kind=cdecl
int pack_float_bits122(unsigned char sign, int exp, unsigned int mant, int unused, unsigned int* out) {
    (void)unused;
    unsigned int bits = ((unsigned int)sign << 31) |
                        (((unsigned int)(exp + 0x7f) << 23) & 0x7f800000u) |
                        (mant & 0x7fffffu);
    *out = bits;
    return 0;
}
