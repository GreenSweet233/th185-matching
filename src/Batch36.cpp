#include "Batch36.hpp"

namespace {
struct LinkNode {
    int key;
    LinkNode* next;
};

struct ListHolder {
    char unknown_0[0x24];
    LinkNode* head;
};
}  // namespace

// ===========================================================================
// 1. if (!flag) 两个调用（0x0049119D，23 字节）
// ===========================================================================
//
// ```asm
// 558bec                push ebp / mov ebp,esp
// 807d0800              cmp  byte [ebp+8], 0
// 750a                  jne  done
// e8 ...                call hdr_a
// e8 ...                call hdr_b
// done:
// b001                  mov  al, 1
// 5dc3                  pop  ebp / ret
// ```
//
// `if (!flag) { a(); b(); } return true;`
//
//@witness func=0x0049119D kind=free
bool if_not_flag(bool flag) {
    if (!flag) {
        hdr_a();
        hdr_b();
    }
    return true;
}

// ===========================================================================
// 2. 关闭句柄（0x004AA0BF，23 字节）
// ===========================================================================
//
// ```asm
// a1 50944c00           mov  eax, [0x4C9450]
// 83f8ff                cmp  eax, -1
// 740c                  je   done
// 83f8fe                cmp  eax, -2
// 7407                  je   done
// 50                    push eax
// ff15 8cf04a00         call dword [0x4AF08C]
// c3                    ret
// ```
//
// 两个哨兵值（-1 / -2）跳过；否则间接调用全局函数指针。
//
//@witness func=0x004AA0BF kind=free
void close_handle() {
    const unsigned v = g_4C9450;
    if (v == 0xffffffffu || v == 0xfffffffeu) {
        return;
    }
    close_4AF08C(v);
}

// ===========================================================================
// 3. 链表查找（0x00490AE1，38 字节，/O1）
// ===========================================================================
//
// ```asm
// 558bec                push ebp / mov ebp,esp
// e8 ...                call fn_491512
// 8b4024                mov  eax, [eax+0x24]  ; head
// 85c0                  test eax, eax
// 740e                  je   not_found
// 8b4d08                mov  ecx, [ebp+8]     ; key
// loop:
// 3908                  cmp  [eax], ecx
// 740c                  je   found
// 8b4004                mov  eax, [eax+4]     ; next
// 85c0                  test eax, eax
// 75f5                  jne  loop
// not_found:
// 33c0 40               xor eax,eax / inc eax  ; 1
// 5dc3                  pop ebp / ret
// found:
// 33c0 5dc3             xor eax,eax ; 0
// ```
//
// ★ 返回类型是 `int`（不是 bool）：/O1 下 `return 1` = `33c0 40`；
//   写成 bool 会得到 `b0 01`（37 字节，字节不同）。
//
//@witness func=0x00490AE1 kind=free
int not_in_list(int key) {
    LinkNode* n = reinterpret_cast<ListHolder*>(fn_491512())->head;
    if (n != 0) {
        for (; n != 0; n = n->next) {
            if (n->key == key) {
                return 0;
            }
        }
    }
    return 1;
}

// ===========================================================================
// 4. 条件初始化（0x0048F906，40 字节，/O1）
// ===========================================================================
//
// ```asm
// 558bec                push ebp / mov ebp,esp
// 803d 886f4d00 00      cmp  byte [0x4D6F88], 0
// 7406                  je   body
// 807d0c00              cmp  byte [ebp+0xC], 0
// 7512                  jne  done
// body:
// ff7508                push [ebp+8]
// e8 ...                call hdr_a
// ff7508                push [ebp+8]
// e8 ...                call hdr_b
// 5959                  pop ecx ×2
// done:
// b001 5dc3             mov al,1 / pop ebp / ret
// ```
//
// `if (g != 0 && flag != 0) return true; hdr_a(p); hdr_b(p); return true;`
//
//@witness func=0x0048F906 kind=free
bool init_pair(void* p, bool flag) {
    if (g_4D6F88 != 0 && flag != 0) {
        return true;
    }
    hdr_a(p);
    hdr_b(p);
    return true;
}