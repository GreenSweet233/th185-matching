#include "Batch154.hpp"

// ===========================================================================
// 0x0048FDEC（9 字节，/O2 /GS- /Oy-）
// 带帧尾跳 thunk：push ebp; mov ebp,esp; pop ebp; jmp 0x48F6E1。
// 与 0x0048F6E1（分配重试循环）同签名同参数；/O2 保留空栈帧并做尾调用。
// 被 0x004715E3 及 0x0048B10F/0x0048B44B/0x0048B622/0x0048B8B2/0x0048B942
// 等 7 处 call（参数为 malloc 尺寸）。
// ===========================================================================
//@witness func=0x0048FDEC kind=cdecl
void* __cdecl alloc_retry_thunk_154(unsigned size) {
    return malloc_retry_48f6e1_141rev6(size);
}
