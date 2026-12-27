#pragma once

// Batch141Rev7：1 个新匹配（FILETIME -> time64 转换，import 时戳 + __stdcall 64 位有符号除法助手）。
extern "C" __declspec(dllimport) void __stdcall imp_time_49d2dd_141rev7(void*);
extern "C" long long __stdcall sub_4aaf60_49d2dd_141rev7(long long value, long long divisor);
