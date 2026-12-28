#include "Batch153.hpp"

// ===========================================================================
// 0x004AB4D0（10 字节，/O2 /GS- /Oy-）
// 10 字节尾跳 thunk：`mov edx, 0x4BD0C0`（"atan2" 名称）+ `jmp 0x4AC5D0`。
// 0x4AC5D0 是双精度 atan2 的 x87 例程（用 edx 指向的名称做 errno 报告）；
// 本函数把名称填进第 2 个 fastcall 参数（edx）后尾调它。
// 全仓只有这一处引用 0x4BD0C0；被约 30 个 float→double 转换点调用。
// ===========================================================================
//@witness func=0x004AB4D0 kind=fastcall
void __fastcall atan2_name_thunk_153(int value) {
    atan2_entry_153(value, g_atan2_name_153);
}
