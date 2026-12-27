#pragma once

// x86 binary64 fields used by the UCRT classifiers in util.obj and ieeemisc.obj.
constexpr unsigned kPositiveInfinityHigh = 0x7ff00000u;
constexpr unsigned kNegativeInfinityHigh = 0xfff00000u;
constexpr unsigned kFractionHigh = 0x000fffffu;
constexpr unsigned kSignalingPayloadHigh = 0x0007ffffu;
constexpr short kExponent = 0x7ff0;
constexpr short kQuietNaNTag = 0x7ff8;
constexpr int kSign = 0x8000;
constexpr int kPositiveInfinityType = 1;
constexpr int kNegativeInfinityType = 2;
constexpr int kQuietNaNType = 3;
constexpr int kSignalingNaNType = 4;

extern "C" int __cdecl _sptype(double value);
extern "C" int __cdecl _fpclass(double value);
