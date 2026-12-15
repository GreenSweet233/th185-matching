#include "Batch68.hpp"

namespace {
constexpr int kNodePayloadBytes = 0x1208;
constexpr int kNodeRecordBytes = 0x10;
}

// ===========================================================================
// 链表释放循环（0x00433980，51 字节，/O2）
// ===========================================================================
//@witness func=0x00433980 kind=thiscall
void ListOwnerProbe68::release_list() {
    for (NodeProbe68* node = head; node; ) {
        NodeProbe68* next = node->next;
        helper_48f711(node->payload, kNodePayloadBytes);
        helper_48f711(node, kNodeRecordBytes);
        node = next;
    }
}
