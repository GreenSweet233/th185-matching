#pragma once

/**
 * 第 77 批：PE 头检查（0x004903BC 66B 与 0x0049DE3A 67B，/O2）。
 * 调用 g_4af1ac(0) 取模块基址，依次检查 MZ、PE、PE32、RVA 数量与目录大小；
 * 4903BC 直接 return 非零判断，49DE3A 写成 if (...) return true; return false;。
 */

extern void* (__stdcall *g_4af1ac)(void*);

constexpr unsigned short kMzMagic = 0x5a4d;
constexpr unsigned int kPeSignature = 0x4550;
constexpr unsigned short kPe32Magic = 0x10b;
constexpr unsigned int kMinRvaCount = 0xe;
