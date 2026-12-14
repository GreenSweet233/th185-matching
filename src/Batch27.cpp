#include "Batch27.hpp"

// ===========================================================================
// 辅助定义（匿名 namespace —— check_bytes.py 会作为 prefix 带进 TU）
// ===========================================================================
//
// ★ 为什么 struct 在这里而不是 hpp：
//   `pe32` 是**自由函数**，check_bytes.py 只在函数签名形如 `Cls::name(` 时
//   才拼入 hpp 的 struct 定义。所以自由函数用到的 struct 必须放这里。
//
// ★ 为什么用命名字段而不是裸偏移：
//   G4 的 `bare_offset_cast` 禁止 `*reinterpret_cast<T*>(p + 0xNN)`。
//   改用命名字段后既过 G4，又让偏移有名字可读。
namespace {

/// PE 头的最小布局（只保留本函数读到的字段）。
///   +0x00 e_magic  = 'MZ' (0x5A4D)
///   +0x3C e_lfanew = PE 头相对偏移
struct DosHeader {
    unsigned short e_magic;    ///< +0x00
    char unknown_2[0x3a];      ///< +0x02..+0x3C
    unsigned int e_lfanew;     ///< +0x3C
};

/// PE 签名 + Optional Header 起始。
///   +0x00 signature = 'PE\0\0' (0x4550)
///   +0x18 magic     = Optional Header Magic（0x10B = PE32）
struct PeHeader {
    unsigned int signature;    ///< +0x00
    char unknown_4[0x14];      ///< +0x04..+0x18
    unsigned short magic;      ///< +0x18
};

}  // namespace

// ===========================================================================
// 1. PE32 头校验
// ===========================================================================
//
// 原版字节（49 字节）：
//
// ```asm
// 558bec                  push ebp / mov ebp,esp
// 8b4508                  mov  eax, [ebp+8]        ; p
// b94d5a0000              mov  ecx, 0x5A4D         ; 'MZ'
// 663908                  cmp  word [eax], cx
// 751d                    jne  fail
// 8b483c                  mov  ecx, [eax+0x3C]     ; e_lfanew
// 03c8                    add  ecx, eax            ; pe = p + e_lfanew
// 8139 50450000           cmp  dword [ecx], 0x4550 ; 'PE\0\0'
// 7510                    jne  fail
// ba0b010000              mov  edx, 0x10B          ; PE32 magic
// 33c0                    xor  eax, eax
// 66395118                cmp  word [ecx+0x18], dx
// 0f94c0                  sete al
// 5dc3                    pop  ebp / ret
// fail:
// 33c0                    xor  eax, eax
// 5dc3                    pop  ebp / ret
// ```
//
// 语义：`p` 指向 MZ 头 → 取 `e_lfanew` 到 PE 签名 → 校验 `0x4550` →
// 再看 Optional Header 的 Magic 是否 `0x10B`（PE32）→ 返回 bool。
//
// 注意原版对 `0x5A4D` 用了寄存器（`mov ecx,0x5A4D` + `cmp [eax],cx`），
// 而 `0x4550` 用立即数（`cmp dword [ecx], 0x4550`）——两种形态都能对上。
//
//@witness func=0x004AADD0 kind=cdecl
int pe32(const void* raw) {
    const unsigned char* p = static_cast<const unsigned char*>(raw);
    const DosHeader* dos = reinterpret_cast<const DosHeader*>(p);
    if (dos->e_magic != 0x5a4d) {
        return 0;
    }
    const PeHeader* pe = reinterpret_cast<const PeHeader*>(p + dos->e_lfanew);
    if (pe->signature != 0x4550) {
        return 0;
    }
    return pe->magic == 0x10b;
}

// ===========================================================================
// 2. 槽位字符串拷贝
// ===========================================================================
//
// 原版字节（56 字节）：
//
// ```asm
// 558bec                  push ebp / mov ebp,esp
// 695508 88000000         imul edx, [ebp+8], 0x88    ; idx * 0x88
// 8b450c                  mov  eax, [ebp+0xC]        ; src
// 81c2 c8630000           add  edx, 0x63C8           ; 槽位数组基址
// 03d1                    add  edx, ecx              ; + this
// 85c0                    test eax, eax
// 7418                    je   empty
// 2bd0                    sub  edx, eax              ; edx = dst - src
// 0f1f440000              nop  dword [eax+eax]       ; 循环对齐
// loop:
// 8a08                    mov  cl, [eax]             ; c = *src
// 8d4001                  lea  eax, [eax+1]          ; src++
// 884c02ff                mov  [edx+eax-1], cl       ; dst[k] = c
// 84c9                    test cl, cl
// 75f3                    jne  loop
// 5dc20800                pop  ebp / ret 8
// empty:
// c60200                  mov  byte [edx], 0         ; 空串
// 5dc20800                pop  ebp / ret 8
// ```
//
// 语义：`slots[idx]` 指向一个以 `0x88` 为步长的槽位，
// 若 `src != 0` 则按字节拷贝到 `\0` 为止，否则把目标首字节置 0。
//
// ★ 关键：`while ((*dst++ = *src++) != 0)` 手写循环能生成与 `strcpy` 相同的字节；
// 两者的 `/O2` 输出都是 56 字节（编译器把 strcpy 内联成同一循环）。
//
// 注意参数顺序：`idx` 在 `[ebp+8]`、`src` 在 `[ebp+0xC]`，
// 且 `ret 8` → thiscall（ecx = this，参数在栈上，被调方清栈）。
//
//@witness func=0x0043FE70 kind=thiscall
void SlotTable::set(int idx, const char* src) {
    char* dst = slots[idx];
    if (src != 0) {
        while ((*dst++ = *src++) != 0) {
        }
    } else {
        dst[0] = 0;
    }
}