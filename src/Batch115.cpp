#include "Batch115.hpp"

// ===========================================================================
// BlockInit115::init（0x0041F9A0，116 字节，/O2）
// ===========================================================================
// 目标: push esi; mov esi,ecx; 两次 memset（+0x118 与 +0x218，各 0x80），
//       add esp,0x18 合并收尾；随后清 +0x298/+0x29c/+0x2a0/+0x2a4/+0x2a8/
//       +0x2ac/+0x2b4（跳过 +0x2b0）。无返回值。
//@witness func=0x0041F9A0 kind=thiscall
void BlockInit115::init() {
    memset(first, 0, 0x80);
    memset(second, 0, 0x80);
    f298 = 0;
    f29c = 0;
    f2a0 = 0;
    f2a4 = 0;
    f2a8 = 0;
    f2ac = 0;
    f2b4 = 0;
}

// ===========================================================================
// PathTable115::set_entry（0x0043FE00，106 字节，/O2）
// ===========================================================================
// 目标: imul edi,index,0x88; add edi,ecx; mov [edi+0x6380],id;
//       test id,id; js ret; mov [edi+0x6384],mode; 若 text 非空：两段内联
//       strcpy 到 +0x6388 与 +0x63c8；否则两处写 0 字节。末尾 ret 0x10。
//@witness func=0x0043FE00 kind=thiscall
void PathTable115::set_entry(int index, int id, int mode, const char* text) {
    entries[index].id = id;
    if (id < 0) {
        return;
    }
    entries[index].mode = mode;
    if (text) {
        strcpy(entries[index].path_a, text);
        strcpy(entries[index].path_b, text);
    } else {
        entries[index].path_a[0] = 0;
        entries[index].path_b[0] = 0;
    }
}
