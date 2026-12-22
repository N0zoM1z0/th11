#include "SecondaryScript.hpp"

// 0x459AA0.
// The native 30-byte body is inline x87 assembly: ECX is homed and reloaded
// for `mov eax, this`, followed by one FSINCOS for both components.
void SecondaryVector2::SetPolar(float angle, float magnitude)
{
    __asm
    {
        mov eax, this
        fld angle
        fsincos
        fmul magnitude
        fstp dword ptr [eax]
        fmul magnitude
        fstp dword ptr [eax + 4]
    }
}
