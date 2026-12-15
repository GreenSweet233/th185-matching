#include "Batch75.hpp"

// ===========================================================================
// 线程启动包装家族（/O2 一个 + /O1 四个）
// ===========================================================================

//@witness func=0x004926C2 kind=free
void start_4926c2(void* arg) {
    void* p = helper_4925d7(kSlot4926c2, &g_4b03fc, &g_4b03f4, &g_4b03fc);
    if (p) {
        g_4af2e4_1(p, arg);
        ((void (*)())p)();
    } else {
        g_4af138();
    }
}

//@witness func=0x004926FD kind=free
void start_4926fd(void* arg) {
    void* p = helper_4925d7(kSlot4926fd, &g_4b0410a, &g_4b0408, &g_4b0410b);
    if (p) {
        g_4af2e4_1(p, arg);
        ((void (*)())p)();
    } else {
        g_4af12c(arg);
    }
}

//@witness func=0x00492738 kind=free
void start_492738(void* arg) {
    void* p = helper_4925d7(kSlot492738, &g_4b0420a, &g_4b0418, &g_4b0420b);
    if (p) {
        g_4af2e4_1(p, arg);
        ((void (*)())p)();
    } else {
        g_4af134(arg);
    }
}

//@witness func=0x00492773 kind=free
void start_492773(void* a, void* b) {
    void* p = helper_4925d7(kSlot492773, &g_4b0434a, &g_4b042c, &g_4b0434b);
    if (p) {
        g_4af2e4_2(p, a, b);
        ((void (*)())p)();
    } else {
        g_4af130(a, b);
    }
}

//@witness func=0x004927B1 kind=free
void start_4927b1(void* a, void* b, void* c) {
    void* p = helper_4925d7(kSlot4927b1, &g_4b0448a, &g_4b0440, &g_4b0448b);
    if (p) {
        g_4af2e4_3(p, a, b, c);
        ((void (*)())p)();
    } else {
        g_4af1b4(a, b);
    }
}
