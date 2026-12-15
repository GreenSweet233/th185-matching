#pragma once

/**
 * 第 46 批：6 个成员 / 静态成员函数（全部逐字节 MATCH）。
 *
 * | 地址 | 长度 | 形态 | flags |
 * |---|---:|---|---|
 * | `0x00431240` | 30 | 成员：按位改写 flags 的第 11 位 | /O2 |
 * | `0x00434020` | 56 | 静态 __stdcall：按 id 遍历敌人链表查找 | /O2 |
 * | `0x0048F650` | 50 | 成员：两级表查找 + 0x10 + 偏移 | /O2 |
 * | `0x00429BA0` | 72 | 静态 __stdcall：按槽位取 id 再查链表 | /O2 |
 * | `0x00402A00` | 65 | 成员：环形表写入两项、计数递增并钳到 15 | /O2 |
 * | `0x004AACC0` | 67 | 静态：PE 节表按 RVA 查找（计数循环）| /O2 |
 *
 * 要点：
 * - `0x00431240`：`flags = (flags & ~0x800u) | ((v << 11) & 0x800u)` 才生成
 *   `xor eax,[ecx+0x144]; and eax,0x800; xor [ecx+0x144],eax`。
 * - `0x00434020`：`Item* result = 0;` 必须在 `if (id == 0)` 之前声明，才会先 `xor ecx,ecx`。
 * - `0x004AACC0`：`unsigned n = sections; for (unsigned i = 0; i < n; ++i)` 才生成计数循环。
 * - `0x0048F650`：结构体开头要留 4 字节（f4 在 +4、f8 在 +8、t1 在 +0x1018）。
 */

struct BitFlagSlot {
    char unknown_0[0x144];
    unsigned flags;
    void set(int v);
};

struct EnemyItem {
    char unknown_0[0x683c];
    int id;
};

struct EnemyNode {
    EnemyItem* item;
    EnemyNode* next;
};

struct EnemyManager {
    char unknown_0[0x48];
    int ids[1];
    char unknown_1[0x4eec];
    EnemyNode* head;
};

struct EnemyLookupById {
    static EnemyItem* __stdcall run(int id);
};

struct EnemyLookupByIndex {
    static EnemyItem* __stdcall run(int idx);
};

struct SlotEntry {
    int unknown_0;
    void* data;
};

struct SlotTable2 {
    char unknown_0[0x10c];
    SlotEntry* entries;
};

struct SlotTable1 {
    char unknown_0[0x1218];
    SlotTable2* table;
};

struct SlotLookup {
    char unknown_0[4];
    int f4;
    int f8;
    char unknown_1[0x100c];
    SlotTable1* t1;
    char* get();
};

struct RingPushSlot {
    int f0;
    char unknown_4[4];
    int f8;
    int arr1[16];
    int arr2[16];
    int counter;
    char unknown_90[0x44];
    int flag;
    void push();
};

struct PeFileHdr {
    unsigned short machine;
    unsigned short sections;
    int tds;
    int ptrSym;
    int numSym;
    unsigned short optSize;
    unsigned short chars;
};

struct PeNtHdr {
    int signature;
    PeFileHdr file;
};

struct PeSectionHdr {
    char name[8];
    unsigned virtualSize;
    unsigned virtualAddress;
    unsigned sizeOfRawData;
    unsigned pointerToRawData;
    char unknown_18[0x10];
};

struct PeSectionFinder2 {
    static PeSectionHdr* find(void* module, unsigned rva);
};

extern EnemyManager* g_enemy_manager;
