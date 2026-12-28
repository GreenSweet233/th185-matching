#include "Batch157.hpp"

// ===========================================================================
// 0x004927F8（29 字节，/O2 /GS- /Oy-）
// push esi; call 0x491512; mov eax,[eax+4]; test eax,eax; je +0x0a;
// mov ecx,eax; call [0x4AF2E4]; call eax; call 0x49EBA2; cc。
// State927F8_157::callback 是二进制见证字段（+0x4），g_4af2e4_157 来自
// ff15 e4f24a00 的间接调用目标；abort_49eba2_157 为 noreturn。
// ===========================================================================
namespace {
struct State927F8_157 {
    char unknown_0[4];
    void* callback;
};
}

//@witness func=0x004927F8 kind=cdecl
void __cdecl run_927f8_157() {
    State927F8_157* st = (State927F8_157*)get_491512_157();
    void* p = st->callback;
    if (p) {
        g_4af2e4_157(p);
        ((void(__cdecl*)(void))p)();
    }
    abort_49eba2_157();
}
