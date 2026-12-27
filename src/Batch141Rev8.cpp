#include "Batch141Rev8.hpp"

namespace {
struct FileTime4904B8 {
    unsigned int dwLowDateTime;
    unsigned int dwHighDateTime;
};

struct LargeInt4904B8 {
    unsigned int LowPart;
    int HighPart;
};
}  // namespace

// ===========================================================================
// 0x004904B8（77 字节，/O1）
// CRT __get_entropy：FILETIME 两字段清零后取系统时间，高/低双字异或，
// 再异或线程 ID、进程 ID、QueryPerformanceCounter 的低/高双字及局部变量
// 自身栈地址后返回。
// ===========================================================================
//@witness func=0x004904B8 kind=cdecl
extern "C" unsigned int __cdecl get_entropy_4904b8_141rev8() {
    FileTime4904B8 systime = { 0, 0 };
    LargeInt4904B8 perfctr;
    unsigned int cookie;
    imp_time_4904b8_141rev8(&systime);
    cookie = systime.dwLowDateTime;
    cookie ^= systime.dwHighDateTime;
    cookie ^= imp_tid_4904b8_141rev8();
    cookie ^= imp_pid_4904b8_141rev8();
    imp_qpc_4904b8_141rev8(&perfctr);
    cookie ^= perfctr.LowPart;
    cookie ^= perfctr.HighPart;
    cookie ^= (unsigned int)&cookie;
    return cookie;
}
