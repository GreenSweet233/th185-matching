#include "Batch141Rev4.hpp"
#include <intrin.h>

namespace {
struct Params1014 {
    int maxlen;
    int len;
    int flags;
};
}  // namespace

// ===========================================================================
// 0x004A11AF（68 字节，/O1 /hotpatch /arch:IA32）
// 读全局 0x4D7810（带 _ReadBarrier()）；为 0 时置 1，查 TEB->PEB->Params
// 的 flags 符号位，非负则调用 0x4A0E51（__stdcall）并视结果升为 2；最后
// _InterlockedExchange 写回全局并返回结果。
// ===========================================================================
//@witness func=0x004A11AF kind=cdecl
extern "C" int __cdecl init_flag_4a11af_141rev4() {
    int result = g_4d7810_141rev4;
    _ReadBarrier();
    if (result == 0) {
        int value = 0;
        result = 1;
        unsigned char* peb = (unsigned char*)__readfsdword(0x30);
        Params1014* params = *(Params1014**)(peb + 0x10);
        if (params->flags >= 0) {
            sub_4a0e51_141rev4(&value);
            if (value == result) result = 2;
        }
        _InterlockedExchange((volatile long*)&g_4d7810_141rev4, result);
    }
    return result;
}
