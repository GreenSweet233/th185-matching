#pragma once

// ZUN's inline x87 assembly for TH185.
//
// TH185 contains 19 byte-identical polar-to-vector conversion functions whose
// bodies execute the x87 instruction `fsincos` (d9 fb). MSVC's C++ frontend
// never synthesizes that instruction from sin/cos calls (see
// evidence/P9-fsincos-definitive.json), so these functions can only be
// reproduced with the same inline assembly blocks ZUN used in TH16:
// th16/src/ZunAsm.h and its callers (AnmPrimitives.cpp, BulletManager.cpp,
// Enemy.cpp) contain the same `mov eax, dst / fld angle / fsincos / fmul ...`
// sequence. Keep the blocks here, behind documented macros; inline asm outside
// this header remains forbidden by G4.
//
// Each macro expands to one braced __asm block and is used as a statement.
// Operands must be plain variable names (locals or parameters): MSVC's inline
// assembler reads variables by name and cannot evaluate C expressions. Inside
// a macro every instruction needs its own __asm prefix, and `;` would start an
// asm comment that swallows the rest of the line, so there is none.

// dst->x = radius_x * cosf(angle); dst->y = radius_y * sinf(angle).
// fsincos leaves cos on top of the x87 stack and sin below it, and dst->x is
// written first (verified by executing the original 0x00404B70 in g2plus).
#define ZUN_ASM_SINCOSMUL_XY(dst, angle, radius_x, radius_y) \
    __asm { \
        __asm mov eax, dst \
        __asm fld angle \
        __asm fsincos \
        __asm fmul radius_x \
        __asm fstp dword ptr [eax] \
        __asm fmul radius_y \
        __asm fstp dword ptr [eax+4] \
    }

// dst->x = radius * cosf(angle); dst->y = radius * sinf(angle).
#define ZUN_ASM_SINCOSMUL(dst, angle, radius) ZUN_ASM_SINCOSMUL_XY(dst, angle, radius, radius)

// *x = radius * cosf(angle); *y = radius * sinf(angle).
// The same with the two results going through separate f32* variables.
// ZUN's TH16 source has this third macro (ZunAsm.h ZUN_ASM_SINCOSMUL_PTRS);
// the 39-byte 0x0047FD20 target executes the identical instruction sequence.
#define ZUN_ASM_SINCOSMUL_PTRS(x, y, angle, radius) \
    __asm { \
        __asm mov eax, x \
        __asm fld angle \
        __asm fsincos \
        __asm fmul radius \
        __asm fstp dword ptr [eax] \
        __asm fmul radius \
        __asm mov eax, y \
        __asm fstp dword ptr [eax] \
    }
