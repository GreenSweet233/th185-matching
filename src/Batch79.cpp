#include "Batch79.hpp"

namespace {
struct Enemy79 {
    char unknown_0[0x632c];
    int hp;
    char unknown_1[0x6368 - 0x6330];
    unsigned char flags;
};
struct Node79 {
    Enemy79* enemy;
    Node79* next;
};
struct Manager79 {
    char unknown_2[0x4f38];
    Node79* list;
};
}

extern "C" Manager79* g_4D7AF4;

// ===========================================================================
// 敌人链表死敌计数（0x00433F60，70 字节，/O2）
// ===========================================================================
//@witness func=0x00433F60 kind=free
int count_dead_enemies_433f60() {
    int count = 0;
    Node79* n = g_4D7AF4->list;
    for (;;) {
        if (!n) break;
        Node79* next = n->next;
        int alive = (n->enemy->flags & 0x31) != 0 || n->enemy->hp > 0;
        if (!alive) ++count;
        n = next;
    }
    return count;
}
