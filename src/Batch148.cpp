#include "Batch148.hpp"

// ===========================================================================
// 0x0049CE0F（43 字节，/O1 /hotpatch /arch:IA32）
// 位图测试：先取位图基址，再判 (p[idx>>3] & (1<<(idx&7))) != 0。
// unsigned idx = i 的独立局部变量是必须的（与 0x0049CD75 同形）。
// ===========================================================================
//@witness func=0x0049CE0F kind=thiscall
bool BitMap148::test(unsigned short i) {
    unsigned idx = i;
    return (get()[idx >> 3] & (1 << (idx & 7))) != 0;
}
