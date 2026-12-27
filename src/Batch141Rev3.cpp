#include "Batch141Rev3.hpp"

namespace {
struct Helper49E6A1_141rev3 {
    void method(int*, int**, int*);
};

struct Helper4A3BED_141rev3 {
    void method(int*, char*, int*);
};
}  // namespace

// ===========================================================================
// 0x0049E9AE（45 字节，/O1 /hotpatch /arch:IA32）
// 取参数地址与两个 2，构造 8 字节临时槽，并以 1 字节匿名对象为 this
// 调 method(&first, &p, &second)；栈槽布局依赖先声明 p、再赋值 second→first。
// ===========================================================================
//@witness func=0x0049E9AE kind=cdecl
extern "C" void __cdecl temp_pair_call_49e9ae_141rev3(int arg) {
    int* p = &arg;
    int first;
    int second;
    second = 2;
    first = 2;
    Helper49E6A1_141rev3 obj;
    obj.method(&first, &p, &second);
}

// ===========================================================================
// 0x004A3CBB（39 字节，/O1 /hotpatch /arch:IA32）
// 两个值为 3 的局部 + 1 字节匿名对象；以对象地址为 this 并同时作为
// char* 实参调用 method(&x, (char*)&obj, &y)。
// ===========================================================================
//@witness func=0x004A3CBB kind=cdecl
extern "C" void __cdecl temp_pair_call_4a3cbb_141rev3() {
    int y = 3;
    int x = 3;
    Helper4A3BED_141rev3 obj;
    obj.method(&x, (char*)&obj, &y);
}
