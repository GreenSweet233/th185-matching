#include "Batch123.hpp"

// 0x004938F1（55 字节，/O1 /hotpatch /arch:IA32）：
// 字符先减 0x20 判 <=0x5A，查 0x4B046C 表（signed char 参数生成 movsx）；
// 三元式 `... ? table[idx] : 0` 才生成目标 eb02 跨过 xor ecx 的布局。
//@witness func=0x004938F1 kind=stdcall
int __stdcall table_map_lookup123(char c, int x) {
    int idx = ((unsigned char)(c - 0x20) <= 0x5a)
                  ? *reinterpret_cast<int*>(0x4B046Cu + (((int)c - 0x20) & 0x7F) * 8)
                  : 0;
    int y = (x + idx * 8) & 0x7F;
    return *reinterpret_cast<int*>(0x4B0468u + y * 8);
}
