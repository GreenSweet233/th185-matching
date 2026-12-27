#include "Batch124.hpp"

#include <intrin.h>



// ===========================================================================
// 0x0049DEFD / 0x0049DF39（各 22 字节，/O2 /hotpatch /arch:IA32）
// 7 个 push 中的 4 个是栈参数：sub3(a, 2/0, 0)。
// ===========================================================================
//@witness func=0x0049DEFD kind=cdecl
int __cdecl wrap3_const2_124(int a) {
    return sub3_124(a, 2, 0);
}

//@witness func=0x0049DF39 kind=cdecl
int __cdecl wrap3_const0_124(int a) {
    return sub3_124(a, 0, 0);
}

// ===========================================================================
// 0x0049382D（26 字节，/O1 /hotpatch /arch=IA32）
// 释放 +0x404 指针并用 and [mem],0 清零（/O1 + IA32 的形状）。
// ===========================================================================
//@witness func=0x0049382D kind=thiscall
void Slot404124::clear() {
    release_obj_124(p);
    p = 0;
}

// ===========================================================================
// 0x00493847 + 0x00498F00（各 36 字节，/O1 /hotpatch /arch:IA32）
// 移动赋值：先释放自身，再接管对方并清空源。
// ===========================================================================
//@witness func=0x00493847+0x00498F00 kind=thiscall
MoveAssign124& MoveAssign124::take(MoveAssign124& other) {
    release_obj_124(p);
    p = 0;
    p = other.p;
    other.p = 0;
    return *this;
}

// ===========================================================================
// 0x00495EE0 + 0x00495EFA（各 26 字节，/O1 /hotpatch /arch:IA32）
// 标志位（+0x14）为真时释放 +0x08 指针并清零标志。
// ===========================================================================
//@witness func=0x00495EE0+0x00495EFA kind=thiscall
void ClearSlot124::clear() {
    if (flag) {
        release_obj_124(p);
        flag = 0;
    }
}

// ===========================================================================
// 0x0049EC6B（21 字节，/O1 /hotpatch /arch:IA32）
// 参数原样传给 0x49EBF3，返回值写入全局 0x4D74FC。
// ===========================================================================
//@witness func=0x0049EC6B kind=cdecl
void __cdecl store_encoded_124(unsigned v) {
    *reinterpret_cast<unsigned*>(0x4D74FCu) = encode_value_124(v);
}

// ===========================================================================
// 0x0049E998（22 字节，/O1 /hotpatch /arch:IA32）
// 2 参数 cdecl 转发：(0x4D74E0, a)。
// ===========================================================================
//@witness func=0x0049E998 kind=cdecl
void __cdecl call_pair_124(unsigned a) {
    sub2_124(reinterpret_cast<void*>(0x4D74E0u), a);
}

// ===========================================================================
// 0x0049F337（26 字节，/O2 /hotpatch /arch:IA32）
// 3 参数转发并补第 4 个参数 0。
// ===========================================================================
//@witness func=0x0049F337 kind=cdecl
int __cdecl wrap4_zero_124(int a, int b, int c) {
    return sub4_124(a, b, c, 0);
}

// ===========================================================================
// 0x0049F4AC（29 字节，/O2 /hotpatch /arch:IA32）
// 4 参数转发并补第 5 个参数 0。
// ===========================================================================
//@witness func=0x0049F4AC kind=cdecl
int __cdecl wrap5_zero_124(int a, int b, int c, int d) {
    return sub5_124(a, b, c, d, 0);
}

// ===========================================================================
// 0x004A6C90（25 字节，/O2 /hotpatch /arch:IA32）
// 4 参数 cdecl 转发到 stdcall 导入函数（callee 清栈，故尾部无 add esp）。
// ===========================================================================
//@witness func=0x004A6C90 kind=cdecl
void __cdecl call_import4_124(void* a, void* b, void* c, void* d) {
    imp4_124(a, b, c, d);
}

// ===========================================================================
// 0x004AA6C9（35 字节，/O2 /hotpatch /arch:IA32）
// 6 参数转发并补第 7 个参数 0。
// ===========================================================================
//@witness func=0x004AA6C9 kind=cdecl
int __cdecl wrap6_zero_124(int a, int b, int c, int d, int e, int f) {
    return sub7_124(a, b, c, d, e, f, 0);
}

// ===========================================================================
// 0x0049D9A3 + 0x00495D5D（各 29 字节，/O1 /hotpatch /arch:IA32）
// 局部 char 输出缓冲转发：sub(a, b, &out, d)；只差调用目标重定位。
// ===========================================================================
//@witness func=0x0049D9A3+0x00495D5D kind=cdecl
int __cdecl probe_out_124(int a, int b, int d) {
    char out;
    return sub_out_124(a, b, &out, d);
}

// ===========================================================================
// 0x0049CF61（38 字节，/O2 /hotpatch /arch:IA32）
// 双步回退：v==start 不动；(v==end && w==0xFFFF) 不动；否则 v-=2。
// ===========================================================================
//@witness func=0x0049CF61 kind=thiscall
void Ring124::back(unsigned short w) {
    int v = index;
    if (v == start) {
        return;
    }
    if (v == end && w == 0xffff) {
        return;
    }
    index = v - 2;
}

// ===========================================================================
// 0x004A51C4（44 字节，/O1 /hotpatch /arch:IA32）
// 前三字节零终止位置：s[0]==0→1，s[1]==0→2，否则 3+(s[2]!=0)。
// ===========================================================================
//@witness func=0x004A51C4 kind=stdcall
int __stdcall len3_124(const char* s) {
    if (s[0] == 0) {
        return 1;
    }
    if (s[1] == 0) {
        return 2;
    }
    return 3 + (s[2] != 0);
}

// ===========================================================================
// 0x0049C199（29 字节，/O1 /hotpatch /arch:IA32）
// 成员子对象 ring 先回调取整，再 step_back；恒返回 true。
// ===========================================================================
//@witness func=0x0049C199 kind=thiscall
bool RingOwner124A::go() {
    int x = cb_54_124(&ring, f68);
    ring.step_back(x);
    return true;
}

// ===========================================================================
// 0x0049C1B6（32 字节，/O1 /hotpatch /arch:IA32）
// 成员子对象 ring 先回调取 16 位值（movzx），再 insert；恒返回 true。
// ===========================================================================
//@witness func=0x0049C1B6 kind=thiscall
bool RingOwner124B::go() {
    unsigned short x = cb_83_124(&ring, f50);
    ring.insert(x);
    return true;
}

// ===========================================================================
// 0x004A40AB（37 字节，/O1 /hotpatch /arch:IA32）
// 低位标志判定：(x&3)==2 且 (x&0xC0)!=0，或 (x&0x800)!=0。
// ===========================================================================
//@witness func=0x004A40AB kind=cdecl
bool __cdecl pred_packed_124(unsigned x) {
    if ((x & 3) == 2 && (x & 0xc0)) {
        return true;
    }
    if (x & 0x800) {
        return true;
    }
    return false;
}

// ===========================================================================
// 0x0049E9DB（41 字节，/O2 /hotpatch /arch:IA32）
// 空指针→-1；a==c 时把全局 0x4C8A4C 写入三字段；返回 0。
// ===========================================================================
//@witness func=0x0049E9DB kind=cdecl
int __cdecl reset_triple_124(unsigned* p) {
    if (!p) {
        return -1;
    }
    if (p[0] == p[2]) {
        unsigned v = g_4c8a4c_124;
        p[0] = v;
        p[1] = v;
        p[2] = v;
    }
    return 0;
}

// ===========================================================================
// 0x004A4A91（41 字节，/O1 /hotpatch /arch:IA32）
// 对 +0xB0 引用计数做 _InterlockedIncrement；空/哨兵 0x4B17E8 返回 0x7FFFFFFF。
// ===========================================================================
//@witness func=0x004A4A91 kind=cdecl
int __cdecl atomic_inc_124(void* p) {
    if (!p || p == reinterpret_cast<void*>(0x4B17E8u)) {
        return 0x7fffffff;
    }
    return _InterlockedIncrement(reinterpret_cast<volatile long*>(static_cast<char*>(p) + 0xb0));
}

// ===========================================================================
// 0x004A4AEB（41 字节，/O2 /hotpatch /arch:IA32）
// 同族 _InterlockedDecrement。
// ===========================================================================
//@witness func=0x004A4AEB kind=cdecl
int __cdecl atomic_dec_124(void* p) {
    if (!p || p == reinterpret_cast<void*>(0x4B17E8u)) {
        return 0x7fffffff;
    }
    return _InterlockedDecrement(reinterpret_cast<volatile long*>(static_cast<char*>(p) + 0xb0));
}

// ===========================================================================
// 0x004A6C64（44 字节，/O1 /hotpatch /arch:IA32）
// 索引映射：p 为空/索引<0/索引>=0xE4 返回 0；否则查 0x4B2AA0 表（步长 8）。
// ===========================================================================
//@witness func=0x004A6C64 kind=cdecl
int __cdecl lookup_table_124(void* p) {
    if (!p) {
        return 0;
    }
    int i = lookup_key_124(p);
    if (i >= 0 && (unsigned)i < 0xe4u) {
        return *reinterpret_cast<int*>(0x4B2AA0u + (unsigned)i * 8);
    }
    return 0;
}

// ===========================================================================
// 0x0049CE3A（35 字节，/O1 /hotpatch /arch:IA32）
// 0→4；3 或 8→8；其余 0。必须写成 if(x!=0){...} return 4 才得目标冷块布局。
// ===========================================================================
//@witness func=0x0049CE3A kind=cdecl
int __cdecl classify_124(int x) {
    if (x != 0) {
        if (x == 3 || x == 8) {
            return 8;
        }
        return 0;
    }
    return 4;
}

// ===========================================================================
// 0x0049EE8C（47 字节，/O2 /hotpatch /arch:IA32）
// 仅接受 0/1，经 _InterlockedExchange 写入全局 0x4D7508 并返回旧值；
// 其他值写 errno=0x16 后返回 -1。
// ===========================================================================
//@witness func=0x0049EE8C kind=cdecl
int __cdecl set_mode_124(int m) {
    if (m != 0 && m != 1) {
        *err_slot_124() = 0x16;
        notify_zero_124();
        return -1;
    }
    return _InterlockedExchange(reinterpret_cast<long volatile*>(0x4D7508u), m);
}

// ===========================================================================
// 0x0049EB72（48 字节，/O1 /hotpatch /arch:IA32）
// 非零时按全局开关调钩子并返回 true；零时返回 sub(0x4B1578, 0x4B15F8)（bool）。
// ===========================================================================
//@witness func=0x0049EB72 kind=cdecl
bool __cdecl conditional_hook_124(bool c) {
    if (c) {
        if (g_4d751c_124) {
            sub_a417d_124();
        }
        return true;
    }
    return sub_4a3bbc_124(reinterpret_cast<const void*>(0x4B1578u),
                          reinterpret_cast<const void*>(0x4B15F8u));
}

// ===========================================================================
// 0x004A1481（48 字节，/O1 /hotpatch /arch:IA32）
// 全局开关为真走 sub(c,0)；否则把 'a'..'z' 转大写。必须单出口局部 r。
// ===========================================================================
//@witness func=0x004A1481 kind=cdecl
int __cdecl normalize_char_124(int c) {
    int r;
    if (g_4d7504_124) {
        r = sub_4a137c_124(c, 0);
    } else {
        r = c;
        if ((unsigned)(r - 0x61) <= 0x19) {
            r -= 0x20;
        }
    }
    return r;
}

// ===========================================================================
// 0x004AA3DC（52 字节，/O1 /hotpatch /arch:IA32）
// 优先级 0x20→5、8→1、4→2、1→3；末支 ((unsigned char)x & 2) * 2（需 movzx）。
// ===========================================================================
//@witness func=0x004AA3DC kind=cdecl
int __cdecl encode_flags_124(unsigned x) {
    int r;
    if (x & 0x20) {
        r = 5;
    } else if (x & 8) {
        r = 1;
    } else if (x & 4) {
        r = 2;
    } else if (x & 1) {
        r = 3;
    } else {
        r = ((unsigned char)x & 2) * 2;
    }
    return r;
}

// ===========================================================================
// 0x0049F051（58 字节，/O1 /hotpatch /arch:IA32）
// 释放堆块：HeapFree 失败时把 errno 设为 errno_map(GetLastError())。
// ===========================================================================
//@witness func=0x0049F051 kind=cdecl
void __cdecl free_mem_124(void* p) {
    if (!p) {
        return;
    }
    if (!HeapFree(g_4d7a68_124, 0, p)) {
        int* e = err_slot_124();
        *e = errno_map_124(GetLastError());
    }
}

// ===========================================================================
// 0x0049EFC9（58 字节，/O1 /hotpatch /arch:IA32）
// 16 位宽字符比较：最多 n 个，遇 0 或不同提前结束，返回 *a-*b。
// ===========================================================================
//@witness func=0x0049EFC9 kind=cdecl
int __cdecl wcmp_124(const unsigned short* a, const unsigned short* b, unsigned n) {
    if (!n) {
        return 0;
    }
    while (--n) {
        unsigned short c = *a;
        if (!c || c != *b) {
            break;
        }
        ++a;
        ++b;
    }
    return *a - *b;
}

// ===========================================================================
// 0x004A17C8（58 字节，/O1 /hotpatch /arch:IA32）
// 周期序号换算：(x-1)/4 - 17 + (x+0x12B)/400 - (x-1)/100。
// ===========================================================================
//@witness func=0x004A17C8 kind=cdecl
int __cdecl score_124(int x) {
    return (x - 1) / 4 - 0x11 + (x + 0x12b) / 400 - (x - 1) / 100;
}

// ===========================================================================
// 0x0049E4FD + 0x0049E52C（各 47 字节，/O1 /hotpatch /arch:IA32）
// 释放以 null 结尾的指针数组，再释放数组本身。
// ===========================================================================
//@witness func=0x0049E4FD+0x0049E52C kind=cdecl
void __cdecl free_pointer_array_124(void** p) {
    if (!p) {
        return;
    }
    for (void** q = p; *q; ++q) {
        release_obj_124(*q);
    }
    release_obj_124(p);
}

// ===========================================================================
// 0x004A42D7（53 字节，/O1 /hotpatch /arch:IA32）
// 释放 0xE00 字节内 64 个步长 0x38 的临界区对象数组，再释放内存。
// ===========================================================================
//@witness func=0x004A42D7 kind=cdecl
void __cdecl free_crit_array_124(char* p) {
    if (!p) {
        return;
    }
    char* end = p + 0xe00;
    for (char* q = p; q != end; q += 0x38) {
        DeleteCriticalSection(q);
    }
    release_obj_124(p);
}

// ===========================================================================
// 0x004A9FE1（59 字节，/O1 /hotpatch /arch:IA32）
// 指针参数必须 `S* volatile` 才会每次从 [ebp+8] 重载；字段顺序：
// a,b,c 清零；e |= -1；f,g,h 清零；最后 _InterlockedExchange(&d,0)。
// ===========================================================================
//@witness func=0x004A9FE1 kind=cdecl
void __cdecl init_atomic_124(int* volatile p) {
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[4] |= -1;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
    _InterlockedExchange(reinterpret_cast<long volatile*>(&p[3]), 0);
}

// ===========================================================================
// 0x0049E5D8 + 0x0049E601（各 41 字节，/O1 /hotpatch /arch:IA32 /guard:cf）
// 遍历 this 起始的 1 个槽并回调：CFG 生成 guard_check_icall + call [ebp+8]。
// ===========================================================================
//@witness func=0x0049E5D8+0x0049E601 kind=thiscall
void CallbackSlot124::run(void (__cdecl *cb)(void*)) {
    for (unsigned* p = reinterpret_cast<unsigned*>(this);
         p != reinterpret_cast<unsigned*>(reinterpret_cast<char*>(this) + 4); ++p) {
        cb(p);
    }
}
