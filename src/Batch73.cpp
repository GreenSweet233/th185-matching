#include "Batch73.hpp"

namespace {
struct InitThing {
    void init(void (*fn)());
};
struct InitThing2 {
    void init(void (*fn)());
};

InitThing g_4d74d0;
InitThing2 g_4d74d4;
void* g_4d74dc;
void* g_4d74d8;
}

// ===========================================================================
// 静态初始化调用序列（0x0049E665，55 字节，/O1）
// ===========================================================================
//@witness func=0x0049E665 kind=free
void init_49e665() {
    g_4d74d0.init(fn_49e62a);
    g_4d74d4.init(fn_49e645);
    helper_49e4fd(g_4d74dc);
    helper_49e52c(g_4d74d8);
}
