#include "Batch121.hpp"

// 0x00494883（49 字节，/O1 /hotpatch /arch:IA32）：
// 参数必须是 int flags（生成 test byte [ebp+8]）；内层 if/return 布局决定分支走向，
// flags&2 分支必须写在前面。
//@witness func=0x00494883 kind=cdecl
bool flag_range_predicate121(int flags, unsigned value) {
    if (flags & 4) {
        return true;
    }
    if ((flags & 1) == 0) {
        return false;
    }
    if (flags & 2) {
        if (value > 0x80000000u) {
            return true;
        }
        return false;
    }
    if (value > 0x7fffffffu) {
        return true;
    }
    return false;
}
