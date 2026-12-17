#include "Batch105.hpp"

// ===========================================================================
// Owner105::reset（0x00433870，162 字节，/O2）
// ===========================================================================
// 目标: push esi; mov esi,ecx; push 0x1008; push 0; lea eax,[esi+0xc]; push eax;
//       call 0x491360(memset); add esp,0xc; 然后 8 组 `and dword [esi+off],~1` +
//       `mov dword [esi+off+4],0`（flags 在 0x1048 起、value 在 +4，步长 0x30）；
//       末尾 mov eax,esi; pop esi; ret。
//       二进制全展开、0 回边；源码也展开写（for 循环源同样 P1 MATCH，但按 G3 判据 loops=1 会报 loop_count_mismatch）。
//@witness func=0x00433870 kind=thiscall
Owner105* Owner105::reset() {
    memset(buffer, 0, 0x1008);
    slots[0].flags &= ~1u;
    slots[1].flags &= ~1u;
    slots[2].flags &= ~1u;
    slots[3].flags &= ~1u;
    slots[4].flags &= ~1u;
    slots[5].flags &= ~1u;
    slots[6].flags &= ~1u;
    slots[7].flags &= ~1u;
    slots[0].value = 0;
    slots[1].value = 0;
    slots[2].value = 0;
    slots[3].value = 0;
    slots[4].value = 0;
    slots[5].value = 0;
    slots[6].value = 0;
    slots[7].value = 0;
    return this;
}