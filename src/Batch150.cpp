#include "Batch150.hpp"

// ===========================================================================
// 0x00473650（24 字节，/O2 /GS- /Oy-）—— U29：function_extent 回溯吞前置跳转表
// 派生类构造函数：非虚基类的 8 字节聚合成员 msg 用 : msg() 零初始化
// （xorps xmm0,xmm0; movq [ecx+4],xmm0），再写 msg.text = 0x4BB210（)
// "bad array new length"），派生类有 virtual 使 vftable 在最后写入 (0x4AF964)。
// ===========================================================================
//@witness func=0x00473650 kind=thiscall
CtorTextObjectX::CtorTextObjectX() {}
