#include "SecondaryEffectPolar.hpp"

// 0x419BB0: the two radii form of the same helper.
// The native 30-byte body is inline x87 assembly: ECX is homed and reloaded
// for `mov eax, this`, followed by one FSINCOS for both components.
void SecondaryEffectPolarVector::SetPolar(float angle, float width, float height)
{
    __asm
    {
        mov eax, this
        fld angle
        fsincos
        fmul width
        fstp dword ptr [eax]
        fmul height
        fstp dword ptr [eax + 4]
    }
}
