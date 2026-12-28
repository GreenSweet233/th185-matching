#pragma once

// Batch158：0x004A2311（66 字节，/O1 /hotpatch /arch:IA32）的源模型。
// 校验/分配失败路径以 5 参 noreturn 0x49D7AD 终止；目标尾部 0xcc 属 U22 填充。

extern "C" int __cdecl check_4a4251_158(int, int, int, int);
extern "C" int __cdecl report_4a159b_158(int, int, int, int, int, int, int, int);
extern "C" __declspec(noreturn) int __cdecl fail_49d7ad_158(int, int, int, int, int);

void __cdecl check_4a2311_158(int a, int b, int c, int d);
