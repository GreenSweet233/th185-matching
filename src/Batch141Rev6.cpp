#include "Batch141Rev6.hpp"

// ===========================================================================
// 0x0048F6E1（48 字节，/O1）
// 分配重试循环：0x493374(size) 成功即返回；失败时调 0x49DA5A(size)，
// 非 0 继续重试，为 0 时按 size==-1 走两个 noreturn 失败处理入口。
// ===========================================================================
//@witness func=0x0048F6E1 kind=cdecl
extern "C" void* __cdecl malloc_retry_48f6e1_141rev6(unsigned size) {
    for (;;) {
        void* p = sub_493374_141rev6(size);
        if (p) return p;
        if (!sub_49da5a_141rev6(size)) break;
    }
    if (size == 0xffffffffu) sub_490062_141rev6();
    sub_490045_141rev6();
}
