#include "Batch88.hpp"

// ===========================================================================
// 等待工作线程退出（0x00402C30，126 字节，/O2）
// ===========================================================================
//@witness func=0x00402C30 kind=thiscall
void ThreadInf88::join_if_running() {
    if (handle == 0) return;
    stop_requested = 1;
    should_run = 0;
    for (;;) {
        if (WaitForSingleObject(handle, 200) != 0x102) break;
        stop_requested = 1;
        should_run = 0;
        Sleep(1);
    }
    CloseHandle(handle);
    handle = 0;
    start = 0;
}
