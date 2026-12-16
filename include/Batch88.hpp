#pragma once

/**
 * 第 88 批：ThreadInf::join_if_running（0x00402C30，126B，/O2）。
 * 设置停止标志并等待工作线程退出，随后关闭句柄并清空 start。
 */

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long ms);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

struct ThreadInf88 {
    char unknown_0[4];
    void* handle;
    unsigned int id;
    int stop_requested;
    int should_run;
    int unk_14;
    void* start;
    void join_if_running();
};
