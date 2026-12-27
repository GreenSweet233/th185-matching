#include "BatchAgentB_01Math.hpp"

#include <float.h>
#include <string.h>

namespace {
template <class Word>
Word binary64_word(const double& value, unsigned offset) {
    Word word;
    memcpy(&word, reinterpret_cast<const unsigned char*>(&value) + offset, sizeof(word));
    return word;
}
} // namespace

//@witness func=0x004AABB0 kind=cdecl
//@witness imm 0x7ff00000
//@witness imm 0xfff00000
//@witness imm 0x7ff8
//@witness imm 0x7ff0
//@witness imm 0x7ffff
extern "C" int __cdecl _sptype(double value) {
    const unsigned high = binary64_word<unsigned>(value, sizeof(unsigned));
    const unsigned low = binary64_word<unsigned>(value, 0);
    short top = binary64_word<short>(value, sizeof(value) - sizeof(short));
    if (high == kPositiveInfinityHigh && low == 0)
        return kPositiveInfinityType;
    if (high == kNegativeInfinityHigh && low == 0)
        return kNegativeInfinityType;
    top &= kQuietNaNTag;
    if (top == kQuietNaNTag)
        return kQuietNaNType;
    if (top == kExponent && ((high & kSignalingPayloadHigh) || low))
        return kSignalingNaNType;
    return 0;
}

//@witness func=0x004AAC0E kind=cdecl
//@witness call 0x004AABB0
//@witness imm 0x7ff0
//@witness imm 0x8000
//@witness imm 0xfffff
extern "C" int __cdecl _fpclass(double value) {
    const unsigned char* bytes = reinterpret_cast<const unsigned char*>(&value);
    unsigned high, low;
    short top;
    memcpy(&high, bytes + sizeof(low), sizeof(high));
    memcpy(&low, bytes, sizeof(low));
    memcpy(&top, bytes + sizeof(value) - sizeof(top), sizeof(top));
    const short exponent = top & kExponent;
    if (exponent == kExponent) {
        switch (_sptype(value)) {
        case kPositiveInfinityType:
            return _FPCLASS_PINF;
        case kNegativeInfinityType:
            return _FPCLASS_NINF;
        case kQuietNaNType:
            return _FPCLASS_QNAN;
        default:
            return _FPCLASS_SNAN;
        }
    }
    const int negative = top & kSign;
    if (!exponent && ((high & kFractionHigh) || low))
        return negative ? _FPCLASS_ND : _FPCLASS_PD;
    if (value == 0.0)
        return negative ? _FPCLASS_NZ : _FPCLASS_PZ;
    return negative ? _FPCLASS_NN : _FPCLASS_PN;
}
