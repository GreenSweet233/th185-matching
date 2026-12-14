#include "Batch37.hpp"

// ===========================================================================
// 1. 单字段校验（0x004944E7 + 0x00495AEE + 0x00495B09，各 27 字节）
// ===========================================================================
//
// ```asm
// 833900                cmp  dword [ecx], 0
// 7513                  jne  ok
// e8 ...                call errno_slot
// c700 16000000         mov  dword [eax], 0x16
// e8 ...                call report_failure
// 32c0                  xor  al, al
// c3                    ret
// ok:
// b001                  mov  al, 1
// c3                    ret
// ```
//
//@witness func=0x004944E7+0x00495AEE+0x00495B09 kind=thiscall
bool SingleSlot::check() {
    if (ptr == 0) {
        *errno_slot() = 0x16;
        report_failure();
        return false;
    }
    return true;
}

// ===========================================================================
// 2. 偏移 8 的单字段校验（0x0049CF87 + 0x0049CFA3，各 28 字节）
// ===========================================================================
//
// 与第 1 个同型，只是判空字段在 +8（`cmp dword [ecx+8], 0`）。
//
//@witness func=0x0049CF87+0x0049CFA3 kind=thiscall
bool Offset8Slot::check() {
    if (ptr == 0) {
        *errno_slot() = 0x16;
        report_failure();
        return false;
    }
    return true;
}

// ===========================================================================
// 3. 双字段校验（0x0049CFBF + 0x0049CFE0，各 33 字节）
// ===========================================================================
//
// ```asm
// 833900                cmp  dword [ecx], 0
// 7513                  jne  second
// err:
// e8 ...                call errno_slot
// c700 16000000         mov  dword [eax], 0x16
// e8 ...                call report_failure
// 32c0                  xor  al, al
// c3                    ret
// second:
// 83791800              cmp  dword [ecx+0x18], 0
// 74e7                  je   err
// b001                  mov  al, 1
// c3                    ret
// ```
//
// `je err` 向后跳到共享错误块；两个 if 各写一段完整报错，字节才一致。
//
//@witness func=0x0049CFBF+0x0049CFE0 kind=thiscall
bool PairSlot::check() {
    if (first == 0) {
        *errno_slot() = 0x16;
        report_failure();
        return false;
    }
    if (second == 0) {
        *errno_slot() = 0x16;
        report_failure();
        return false;
    }
    return true;
}
