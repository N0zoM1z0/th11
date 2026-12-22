#include "LaserInitialPolarVector.hpp"

// 0x4288B0: the laser copy.
// The native 30-byte body is inline x87 assembly: ECX is homed and reloaded
// for `mov eax, this`, followed by one FSINCOS for both components.
void LaserInitialPolarVector::SetPolar(float angle, float magnitude)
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
