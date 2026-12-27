#include "BatchAgentB_01Sse.hpp"

#include <xmmintrin.h>

//@witness func=0x004AB34B kind=cdecl
//@witness disp 0x004D72EC
//@witness imm 0x3f
//@witness imm 0xc00002b4
//@witness imm 0xc00002b5
extern "C" long __cdecl _filter_x86_sse2_floating_point_exception_default(long exception_code) {
    if (__isa_available < 1 || (exception_code != kMultipleFaults && exception_code != kMultipleTraps))
        return exception_code;
    const unsigned status = _mm_getcsr() ^ _MM_EXCEPT_MASK;
    if (!(status & (_MM_MASK_INVALID | _MM_EXCEPT_INVALID)))
        return kInvalid;
    if (!(status & (_MM_MASK_DIV_ZERO | _MM_EXCEPT_DIV_ZERO)))
        return kDivideByZero;
    if (!(status & (_MM_MASK_DENORM | _MM_EXCEPT_DENORM)))
        return kInvalid;
    if (!(status & (_MM_MASK_OVERFLOW | _MM_EXCEPT_OVERFLOW)))
        return kOverflow;
    if (!(status & (_MM_MASK_UNDERFLOW | _MM_EXCEPT_UNDERFLOW)))
        return kUnderflow;
    if (!(status & (_MM_MASK_INEXACT | _MM_EXCEPT_INEXACT)))
        return kInexact;
    return exception_code;
}
