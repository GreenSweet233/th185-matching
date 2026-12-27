#include "Batch141Rev10.hpp"

namespace {

// 通过宏直接读取栈上 double 参数的 32/16 位切片，避免 union 赋值引入 fld/fstp；
// 与 AGENTS.md §0.2 代码生成规则 4（宏让偏移折叠进 disp8）同源。
// 放在匿名 namespace 内，check_bytes.py 的 TU 组装会一并带入。
#define DOUBLE_LO (*(unsigned*)&d)
#define DOUBLE_HI (*((unsigned*)&d + 1))
#define DOUBLE_HIW (*((unsigned short*)&d + 3))

}  // namespace

// ===========================================================================
// 0x004AABB0（94 字节，/O1 /hotpatch /arch:IA32）
// double 分类：±inf → 1/2，quiet NaN → 3，signaling NaN → 4，其余 → 0。
// ===========================================================================
//@witness func=0x004AABB0 kind=cdecl
int __cdecl classify_double_141rev10(double d) {
    unsigned lo = DOUBLE_LO;
    if (DOUBLE_HI == 0x7ff00000 && lo == 0) {
        return 1;
    }
    if (DOUBLE_HI == 0xfff00000 && lo == 0) {
        return 2;
    }
    if ((DOUBLE_HIW & 0x7ff8) == 0x7ff8) {
        return 3;
    }
    if ((DOUBLE_HIW & 0x7ff8) == 0x7ff0 &&
        ((DOUBLE_HI & 0x7ffff) != 0 || lo != 0)) {
        return 4;
    }
    return 0;
}
