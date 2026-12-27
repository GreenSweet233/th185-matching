#include "Batch141Rev9.hpp"

namespace {
struct Param4A402B {
    int* field0;
    void* field4;
    int* field8;
    int fieldC;
    int field10;
};

struct Helper4A402B {
    void method(int*, Param4A402B*, int*);
};
}  // namespace

// ===========================================================================
// 0x004A402B（77 字节，/O1 /hotpatch /arch:IA32）
// 以局部 bool 参数地址、两个清零 int 与 5 字段参数结构（两个 8 常量字段）
// 构造分发参数，空对象作 this 调 method(&p.fieldC, &p, &p.field10)，
// 最后按 flag 选择 localA 或 localB 返回。
// ===========================================================================
//@witness func=0x004A402B kind=cdecl
extern "C" int __cdecl dispatch_wrapper_4a402b_141rev9(bool flag) {
    Param4A402B p;
    int localA = 0;
    int localB = 0;
    Helper4A402B obj;
    p.field0 = &localA;
    p.field4 = &flag;
    p.field8 = &localB;
    p.field10 = 8;
    p.fieldC = 8;
    obj.method(&p.fieldC, &p, &p.field10);
    return flag ? localA : localB;
}
