#pragma once

/**
 * 第 79 批：敌人链表死敌计数（0x00433F60，70B，/O2）。
 * 全局 Manager 指针 g_4D7AF4 的 +0x4F38 为 Node 链表；
 * 每个 Enemy 的 flags 在 +0x6368（bit0/4/5 为存活类标记），hp 在 +0x632C。
 */
