#pragma once

// x86 NTSTATUS values reported for scalar SSE floating-point exceptions.
extern "C" int __isa_available;
constexpr long kMultipleFaults = static_cast<long>(0xc00002b4u);
constexpr long kMultipleTraps = static_cast<long>(0xc00002b5u);
constexpr long kInvalid = static_cast<long>(0xc0000090u);
constexpr long kDivideByZero = static_cast<long>(0xc000008eu);
constexpr long kOverflow = static_cast<long>(0xc0000091u);
constexpr long kUnderflow = static_cast<long>(0xc0000093u);
constexpr long kInexact = static_cast<long>(0xc000008fu);

extern "C" long __cdecl _filter_x86_sse2_floating_point_exception_default(long exception_code);
