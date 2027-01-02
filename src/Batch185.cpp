#include "Batch185.hpp"

// Batch185: 1 vtable slot target, v142 /MT /O2 /GS- /Oy-.
//
// ★ 关键 codegen：act(1)/act(2) 必须写成 thiscall 成员调用 ——
//   这样 ecx（o）在符号测试处保持活跃，v 被分配到 edx
//   （目标 8b91/8d82/85d2），而非复用 ecx（8b89/8d81/85c9）。

extern "C" unsigned char g_4ce68c_185;
extern "C" VtSlot185A* g_4d7c3c_185;

//@witness func=0x0040AB70 kind=thiscall
int VtSlot185A::probe() {
    VtSlot185A* o = g_4d7c3c_185;
    if (o->f4809c & 0x180u) return 0;
    int v = o->f62c;
    if ((unsigned)(v + 0x5bff) <= 0xb7feu) return 0;
    if (v < 0) { if (!(g_4ce68c_185 & 0x40)) return 0; o->act(1); return 1; }
    if (v > 0) { if (!(g_4ce68c_185 & 0x80)) return 0; o->act(2); return 2; }
    return 0;
}
