#include "Batch50.hpp"

// ===========================================================================
// flags bit4 -> 日志 4/2 + 表项置 1（0x0045ADC0，73 字节）
// ===========================================================================
//
// ```asm
// 558bec                  push ebp / mov ebp,esp
// f605 e4544d00 10        test byte [0x4d54e4],0x10
// 7413                    je skip4
// 68 70944b00 6a00 6a04 b9 a03e5700 e8 ...
// skip4: 68 70944b00 ff7508 b9 a03e5700 6a02 e8 ...
// a1 487c4d00             mov eax,[0x4d7c48]
// 8b4d0c                  mov ecx,[ebp+0xc]
// c68408 ee620200 01      mov byte [eax+ecx+0x262ee],1
// 33c0 5d c20800          xor eax,eax / pop ebp / ret 8
// ```
//
//@witness func=0x0045ADC0 kind=stdcall
int __stdcall LogProbe50::toggle(int a, int idx) {
    if (g_flags_4d54e4 & 0x10) g_log_sink_573ea0.log(4, 0, g_msg_4b9470);
    g_log_sink_573ea0.log(2, a, g_msg_4b9470);
    g_table_4d7c48[idx + 0x262ee] = 1;
    return 0;
}
