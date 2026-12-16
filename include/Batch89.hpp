#pragma once

/**
 * 第 89 批：WAV 块解析（0x00478E70，88B，/O2）。
 * 逐块读取 chunk size 并比较 4 字节 tag，命中返回 data+8。
 */
