#include "Batch141Rev.hpp"
#include <errno.h>
#include <intrin.h>

namespace {
struct FlaggedObj141 {
    void* field_00;
    void* field_04;
    void* field_08;
    unsigned flags;
};

struct RefCounted141 {
    char unknown_00[0xc];
    int refcnt;
};

struct FieldB0Obj141 {
    char unknown_00[0xb0];
    int field_b0;
};

struct FlagHolder141 {
    char unknown_00[0xc];
    unsigned flags;
};

struct FinalizeObj141 {
    char unknown_00[0xc];
    unsigned flags;
    char unknown_10[0xc];
    void* field_1c;
};
}  // namespace

// ===========================================================================
// 0x004A6B7E（64 字节，/O1 /hotpatch /arch:IA32）
// 读 +0xC 标志位（_ReadBarrier）：bit13 与 bit6 均置位时释放 +4 指针，
// 原子清除位掩码 0xFFFFFEBF，并把 +4/+0/+8 三个字段清零。
// ===========================================================================
//@witness func=0x004A6B7E kind=cdecl
void __cdecl release_flagged_obj_141rev(void* objRaw) {
    FlaggedObj141* obj = (FlaggedObj141*)objRaw;
    unsigned flagsNow = obj->flags;
    _ReadBarrier();
    if ((unsigned char)(flagsNow >> 13) & 1) {
        unsigned flagsAgain = obj->flags;
        _ReadBarrier();
        if ((unsigned char)(flagsAgain >> 6) & 1) {
            sub_49f051_141rev(obj->field_04);
            _InterlockedAnd((volatile long*)&obj->flags, 0xfffffebf);
            obj->field_04 = 0;
            obj->field_00 = 0;
            obj->field_08 = 0;
        }
    }
}

// ===========================================================================
// 0x004A4C16（80 字节，/O1 /hotpatch /arch:IA32）
// 引用计数指针槽赋值：空参返回 0；同值直接返回；写入新值并加引用；
// 旧值非空则减引用，归零且非静态哨兵 0x4C8B48 时销毁。
// ===========================================================================
//@witness func=0x004A4C16 kind=cdecl
void* __cdecl assign_ref_slot_141rev(void** slot, void* obj) {
    if (obj == 0 || slot == 0) return 0;
    void* oldObj = *slot;
    if (oldObj == obj) return obj;
    *slot = obj;
    sub_4a48cc_141rev(obj);
    if (oldObj != 0) {
        sub_4a4b14_141rev(oldObj);
        if (((RefCounted141*)oldObj)->refcnt == 0 && oldObj != (void*)0x4c8b48) {
            sub_4a4949_141rev(oldObj);
        }
    }
    return obj;
}

// ===========================================================================
// 0x004A4ABA（49 字节，/O1 /hotpatch /arch:IA32）
// 删除对象：非空且非静态哨兵 0x4B17E8、+0xB0 计数为 0 时，先调 0x4A46C5
// 再释放对象本身。
// ===========================================================================
//@witness func=0x004A4ABA kind=cdecl
void __cdecl delete_sentinel_obj_141rev(void* obj) {
    if (obj != 0 && obj != (void*)0x4b17e8) {
        int count = ((FieldB0Obj141*)obj)->field_b0;
        _ReadBarrier();
        if (count == 0) {
            sub_4a46c5_141rev(obj);
            sub_49f051_141rev(obj);
        }
    }
}

// ===========================================================================
// 0x004A4078（51 字节，/O2 /hotpatch /arch:IA32）
// 对象 +0xC 的 bit13 置位时调用谓词 0x4A40AB(flags)；谓词为假则递增
// 计数并返回 false，谓词为真返回 true；其余路径返回 false。
// ===========================================================================
//@witness func=0x004A4078 kind=cdecl
bool __cdecl check_flag_predicate_141rev(void* objRaw, int* counter) {
    FlagHolder141* obj = (FlagHolder141*)objRaw;
    if (obj) {
        unsigned flags = obj->flags;
        _ReadBarrier();
        if ((unsigned char)(flags >> 13) & 1) {
            if (!sub_4a40ab_141rev(flags)) {
                ++*counter;
                return false;
            }
            return true;
        }
    }
    return false;
}

// ===========================================================================
// 0x004A4135（72 字节，/O1 /hotpatch /arch:IA32）
// 空对象走 0x4A402B；非空先调 0x4A40D0，非零返回 -1；再查 +0xC 的
// bit11，置位时若 0x4A7F6E(0x4A0894(obj)) 非零则返回 -1，否则返回 0。
// ===========================================================================
//@witness func=0x004A4135 kind=cdecl
int __cdecl validate_flag_obj_141rev(void* obj) {
    if (obj == 0) return sub_4a402b_141rev(obj);
    if (sub_4a40d0_141rev(obj) != 0) return -1;
    unsigned flags = ((FlagHolder141*)obj)->flags;
    _ReadBarrier();
    if ((unsigned char)(flags >> 11) & 1) {
        if (sub_4a7f6e_141rev(sub_4a0894_one_141rev(obj)) != 0) return -1;
    }
    return 0;
}

// ===========================================================================
// 0x004A90D4（119 字节，/O1 /hotpatch /arch:IA32）
// 终结对象：空参写 errno=EINVAL 并走无效参数处理返回 -1；+0xC 的 bit13
// 置位时取 0x4A40D0 结果、调 0x4A6B7E、0x4A9EB8(0x4A0894(obj))，负值
// 归 -1，否则释放并清空 +0x1C 指针；最后调用 0x4A9FE1(obj) 并返回结果。
// ===========================================================================
//@witness func=0x004A90D4 kind=cdecl
int __cdecl finalize_flagged_obj_141rev(void* obj) {
    if (obj == 0) {
        *sub_49f104_141rev() = EINVAL;
        sub_49d79d_141rev();
        return -1;
    }
    FinalizeObj141* state = (FinalizeObj141*)obj;
    int result = -1;
    unsigned flags = state->flags;
    _ReadBarrier();
    if ((unsigned char)(flags >> 13) & 1) {
        result = sub_4a40d0_141rev(state);
        sub_4a6b7e_callee_141rev(state);
        if (sub_4a9eb8_141rev(sub_4a0894_one_141rev(state)) < 0) {
            result = -1;
        } else if (state->field_1c != 0) {
            sub_49f051_141rev(state->field_1c);
            state->field_1c = 0;
        }
    }
    sub_4a9fe1_141rev(state);
    return result;
}
