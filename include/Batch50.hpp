#pragma once

/**
 * 第 50 批：1 个日志包装函数（| 地址 | 长度 | 形态 | flags | 逐字节 MATCH）。
 *
 * | 地址 | 长度 | 形态 | flags |
 * |---|---:|---|---|
 * | `0x0045ADC0` | 73 | 若 flags bit4 则先记 4，再记 2，最后把表[idx+0x262ee] 置 1 | /O2 |
 *
 * 要点：
 * - `0x0045ADC0` 的第二个形参是 C 的 stdcall（ret 8），日志 sink 是全局对象（不是指针）：
 *   `extern Logger g_logger; g_logger.log(...)` 生成 `mov ecx, abs; call ...`。
 * - 表 0x4D7C48 是 `char*` 指针（先 `mov eax,[abs]`，再 `[eax+idx+0x262ee]`）；
 *   声明成 `char[]` 会变成绝对数组基址，差 8 字节。
 */

struct LogSink50 {
    void log(int a, int b, const char* msg);
};

extern LogSink50 g_log_sink_573ea0;
extern unsigned g_flags_4d54e4;
extern char g_msg_4b9470[];
extern char* g_table_4d7c48;

struct LogProbe50 {
    static int __stdcall toggle(int a, int idx);
};
