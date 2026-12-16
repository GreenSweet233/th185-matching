#pragma once

/**
 * 第 83 批：文件存在性检查（0x00402270，128B，/O2）。
 * 使用 g_CriticalSections.cs[2] 保护 CreateFileA / CloseHandle 检查。
 */
