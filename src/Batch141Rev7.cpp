#include "Batch141Rev7.hpp"

namespace {
struct FileTime49D2DD {
    unsigned int low;
    unsigned int high;
};
}  // namespace

// ===========================================================================
// 0x0049D2DD（94 字节，/O1 /hotpatch /arch:IA32）
// FILETIME 转 time64：GetSystemTimeAsFileTime 取 64 位时间，减 1601→1970
// 的 100ns 差值 0x019DB1DED53E8000；超过 0x0483F078DD478000 返回 -1，
// 否则调用 __stdcall 64 位有符号除法助手 0x4AAF60 除以 10^7；可选写回 out。
// ===========================================================================
//@witness func=0x0049D2DD kind=cdecl
extern "C" long long __cdecl ft_to_time64_49d2dd_141rev7(long long* out) {
    FileTime49D2DD ft = {0, 0};
    imp_time_49d2dd_141rev7(&ft);
    long long v = *(long long*)&ft;
    v -= 0x019db1ded53e8000LL;
    long long t;
    if (v < 0x0483f078dd478000LL) {
        t = sub_4aaf60_49d2dd_141rev7(v, 0x989680LL);
    } else {
        t = -1;
    }
    if (out) *out = t;
    return t;
}
