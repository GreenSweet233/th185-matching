#include "Batch120.hpp"

// 0x00494650（34 字节，/O2 /hotpatch /arch:IA32）：注意 `(unsigned)(index+1) > 0x100`
// 时必须 `return` 否则早期返回布局与目标 `ja` 跳后相反。
//@witness func=0x00494650 kind=cdecl
unsigned table_lookup_mask120(const unsigned short* table, int index, unsigned mask) {
    if ((unsigned)(index + 1) <= 0x100u) {
        return table[index] & mask;
    }
    return 0;
}

// 0x004935AD（49 字节，/O1 /hotpatch /arch:IA32）：switch 只列 2/3/12 三种
// case，13 用后面的 if 单独判断——这样 O1 才生成目标 dec/sub 链 + cmp [ebp+0x14],0xd。
//@witness func=0x004935AD kind=cdecl
bool classify_char120(int unused_a, int unused_b, char ch, int kind) {
    (void)unused_a;
    (void)unused_b;
    switch (kind) {
    case 2:
        return false;
    case 3:
    case 12:
        return true;
    default:
        break;
    }
    if (kind == 13) {
        return false;
    }
    if (ch == 'c' || ch == 's') {
        return false;
    }
    return true;
}
