#include "Batch158.hpp"

// ===========================================================================
// 0x004A2311（66 字节，/O1 /hotpatch /arch:IA32）
// 8bff 序言 + 带帧检查：先 push 0x20 / [ebp+8] / 0x40 / [ebp+0xc] 调 0x4A4251；
// 成功则 push 8 参（含 -1、0x40）调 0x4A159B 并返回；失败则 5 次 push eax（eax=0）
// 调 noreturn 0x49D7AD，末尾 0xcc 为 U22 尾部填充。
// ===========================================================================
//@witness func=0x004A2311 kind=cdecl
void __cdecl check_4a2311_158(int a, int b, int c, int d) {
    int r = check_4a4251_158(b, 0x40, a, 0x20);
    if (r == 0) {
        report_4a159b_158(d, r, a, -1, c, 0x40, r, r);
        return;
    }
    fail_49d7ad_158(0, 0, 0, 0, 0);
}
