#pragma once

// Batch122：2 个 8bff hotpatch 族浮点位打包函数（64 位位模式构造）。
void pack_double_nan122(unsigned char sign, unsigned int* out);
int pack_float_bits122(unsigned char sign, int exp, unsigned int mant, int unused, unsigned int* out);
