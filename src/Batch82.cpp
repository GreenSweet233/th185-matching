#include "Batch82.hpp"

#include <cstring>

// ===========================================================================
// 队列弹出并有 count 时左移数组（0x00421CF0，40 字节，/O2）
// ===========================================================================
//@witness func=0x00421CF0 kind=thiscall
int Cls82::pop() {
    if (count > 0) {
        int v = values[0];
        --count;
        memcpy(values, values + 1, 0x7f * 4);
        return v;
    }
    return 0;
}
