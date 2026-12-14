#include "Batch43.hpp"

// 匿名 namespace 里的定义：check_bytes 的自由函数路径只带入 cpp 的匿名 namespace 块，
// 所以带自定义类型的全局必须定义在这里（只写 extern 会因内部链接无定义报 C7631）。
namespace {
struct LookupEntry {
    char unknown_0[24];
};
LookupEntry g_lookup_entries[1];
unsigned char g_entry_counts[1];

struct CallManager {
    char unknown_0[0x3120808];
    int first;
    int second;
    void call1(int);
    void call2(int);
};
CallManager* g_call_manager;
}  // namespace

// ===========================================================================
// 1. 释放表项并递减计数（0x00404D20，44 字节）
// ===========================================================================
//
// ```asm
// 558bec                  push ebp / mov ebp,esp
// 803d f69f5200 00        cmp  byte [g_entry_enabled], 0
// 741c                    je   done
// 56                      push esi
// 8b7508                  mov  esi, [ebp+8]        ; idx
// 8d0476                  lea  eax, [esi+esi*2]    ; idx*3
// 8d04c5 989e5200         lea  eax, [eax*8+0x529e98] ; idx*24 + base
// 50                      push eax
// ff15 80f04a00           call dword [g_release_entry]  ; stdcall
// fe8e e89f5200           dec  byte [esi+0x529fe8]     ; --counts[idx]
// 5e                      pop  esi
// done:
// 5d c20400               pop  ebp / ret 4
// ```
//
//@witness func=0x00404D20 kind=stdcall
void __stdcall release_entry(int idx) {
    if (g_entry_enabled != 0) {
        g_release_entry(&g_lookup_entries[idx]);
        --g_entry_counts[idx];
    }
}

// ===========================================================================
// 2. 管理员两次调用（0x00408450，35 字节）
// ===========================================================================
//
// ```asm
// 56                      push esi
// 8b35 889e5200           mov  esi, [g_call_manager]
// 8bce                    mov  ecx, esi
// ffb6 08081203           push [esi+0x3120808]     ; first
// e8 ...                  call call1
// ffb6 0c081203           push [esi+0x312080c]     ; second
// 8bce                    mov  ecx, esi
// e8 ...                  call call2
// 5e c3                   pop  esi / ret
// ```
//
//@witness func=0x00408450 kind=free
void sync_two_calls() {
    CallManager* p = g_call_manager;
    p->call1(p->first);
    p->call2(p->second);
}

// ===========================================================================
// 3. 四个函数指针调用（0x0048FBE1，40 字节）
// ===========================================================================
//
// ```asm
// 558bec                  push ebp / mov ebp,esp
// 6a00                    push 0
// ff15 a0f14a00           call dword [g_api1]       ; stdcall(0)
// ff7508                  push [ebp+8]              ; p
// ff15 a4f14a00           call dword [g_api2]       ; stdcall(p)
// 68 090400c0             push 0xc0000409
// ff15 9cf14a00           call dword [g_api3]       ; stdcall(0xc0000409)
// 50                      push eax
// ff15 6cf14a00           call dword [g_api4]       ; stdcall(result)
// 5d c3                   pop  ebp / ret
// ```
//
//@witness func=0x0048FBE1 kind=free
void notify_api(void* p) {
    g_api1(0);
    g_api2(p);
    g_api4(g_api3(0xc0000409));
}
