#include "SecondaryPlayerDrop.hpp"

// 0x424670.
// The native 30-byte body is inline x87 assembly: ECX is homed and reloaded
// for `mov eax, this`, followed by one FSINCOS for both components.
void SecondaryDropPolarVector::SetPolar(float angle, float speed)
{
    __asm
    {
        mov eax, this
        fld angle
        fsincos
        fmul speed
        fstp dword ptr [eax]
        fmul speed
        fstp dword ptr [eax + 4]
    }
}
