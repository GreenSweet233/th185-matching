#pragma once

/**
 * 第 84 批：文件读写（0x004022F0，310B；0x00402430，182B；0x00402560，87B；/O2）。
 * 使用 g_CriticalSections84.cs[2] 保护 Windows 文件 API。
 */

extern void zun_log(const char* fmt, ...);
