#pragma once

// Batch120：2 个 8bff hotpatch 族叶子（表查找 + 分类谓词）。

unsigned table_lookup_mask120(const unsigned short* table, int index, unsigned mask);
bool classify_char120(int unused_a, int unused_b, char ch, int kind);
