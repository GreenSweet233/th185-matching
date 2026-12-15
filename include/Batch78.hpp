#pragma once

/**
 * 第 78 批：字符串 XOR 解密（0x00471080，44B；0x004710F0，87B；/O2）。
 * 固定输出缓冲 0x57A2A0；key 从 0x77 起，step 从 7 起，每字节 step += 0x10。
 * 0x4710F0 先按 index 查 g_4D7C70 记录，再从 g_4D7D74 按两个参数拼出源串。
 */

extern char g_57A2A0[];
extern char g_4D7D74[];
