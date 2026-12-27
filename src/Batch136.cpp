#include "Batch136.hpp"

// ===========================================================================
// 0x00498E78（68 字节，/O1 /hotpatch /arch:IA32）
// 6 栈参 thiscall（ret 0x18）：写 f0=a/f4=b，把 src 的 12 字节复制到 tr，
// 内嵌 InnerA135（+0x18）以 (a,b,c) 初始化，再写 +0x68=d/+0x6C=e/+0x70=0，返回 this。
// ===========================================================================
//@witness func=0x00498E78 kind=thiscall
OuterA135* OuterA135::init(Triple135* src, int a, int b, int c, int d, int e) {
    f0 = a;
    f4 = b;
    tr = *src;
    inner.init(a, b, c);
    f68 = d;
    f6c = e;
    f70 = 0;
    return this;
}

// ===========================================================================
// 0x00498EBC（68 字节，/O1 /hotpatch /arch:IA32）
// 同型 B：内嵌 InnerB135（+0x18）后写 +0x50=d/+0x54=e/+0x58=0。
// ===========================================================================
//@witness func=0x00498EBC kind=thiscall
OuterB135* OuterB135::init(TripleB135* src, int a, int b, int c, int d, int e) {
    f0 = a;
    f4 = b;
    tr = *src;
    inner.init(a, b, c);
    f50 = d;
    f54 = e;
    f58 = 0;
    return this;
}
