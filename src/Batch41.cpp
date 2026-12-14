#include "Batch41.hpp"

extern "C" void* __cdecl memset(void*, int, unsigned);

namespace {
struct InputState {
    char unknown_0[0x2c];
    unsigned char flags;
    char unknown_1[3];
    unsigned short value;
    char unknown_2[0x12];
};
}  // namespace

// ===========================================================================
// 1. 关闭全局句柄（0x004025C0，46 字节）
// ===========================================================================
//
// ```asm
// a1 d0ef4c00           mov  eax, [g_handle_value]
// 83f8ff                cmp  eax, -1
// 7421                  je   done
// 50                    push eax
// ff15 8cf04a00         call dword [g_close_handle1]  ; stdcall
// 803d f69f5200 00      cmp  byte [g_flag_529FF6], 0
// 7411                  je   done
// 68 c89e5200           push 0x529EC8
// ff15 80f04a00         call dword [g_close_handle2]  ; stdcall
// fe0d ea9f5200         dec  byte [g_counter_529FEA]
// done:
// 33c0 c3               xor eax,eax / ret
// ```
//
//@witness func=0x004025C0 kind=free
int close_global_handles() {
    int handle = g_handle_value;
    if (handle != -1) {
        g_close_handle1(handle);
        if (g_flag_529FF6 != 0) {
            g_close_handle2(reinterpret_cast<void*>(0x529ec8));
            --g_counter_529FEA;
        }
    }
    return 0;
}

// ===========================================================================
// 2. 读取输入状态（0x00490383，49 字节，/O1）
// ===========================================================================
//
// ```asm
// 558bec                push ebp / mov ebp,esp
// 83ec44                sub  esp, 0x44
// 6a44                  push 0x44
// 8d45bc                lea  eax, [ebp-0x44]
// 6a00                  push 0
// 50                    push eax
// e8 ...                call memset
// 83c40c                add  esp, 0xc
// 8d45bc                lea  eax, [ebp-0x44]
// 50                    push eax
// ff15 60f14a00         call dword [g_read_input]  ; stdcall
// f645e801              test byte [ebp-0x18], 1     ; +0x2c
// 7406                  je   fallback
// 0fb745ec              movzx eax, word [ebp-0x14]  ; +0x30
// c9 c3                 leave / ret
// fallback:
// 6a0a 58               push 0xa / pop eax
// c9 c3                 leave / ret
// ```
//
//@witness func=0x00490383 kind=free
int read_input_state() {
    InputState state;
    memset(&state, 0, sizeof(state));
    g_read_input(&state);
    if (state.flags & 1) {
        return state.value;
    }
    return 10;
}
