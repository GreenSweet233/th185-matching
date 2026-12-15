#pragma once

/**
 * 第 59 批：1 个游标推进 + 结果钳位成员（| 地址 | 长度 | 形态 | flags | 逐字节 MATCH）。
 *
 * | 地址 | 长度 | 形态 | flags |
 * |---|---:|---|---|
 * | `0x00493C07` | 38 | bool 成员：tag!=0x2a 时 helper(&result)；否则 cursor+=4，取上一 int，负数钳 -1 | /O1 /arch:IA32 |
 *
 * 关键：U27 近失配。SSE2/默认 /O2 /O1 都把 `if (value<0) result=-1` 编成 cmovs（39B），
 * 而目标用 `test eax,eax; jns +3; or dword [edx],-1` —— 用 `/O1 /arch:IA32`
 * （禁用 CMOV，走 branch 代码）即逐字节 MATCH。
 */

extern bool __stdcall helper_493995(int* result);

struct CursorClsProbe59 {
    char unknown_0[0x14];
    char* cursor;
    char unknown_1[0x10];
    int result;
    char unknown_2[5];
    unsigned char tag;
    bool step();
};
