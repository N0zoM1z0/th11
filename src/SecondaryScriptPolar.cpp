#include "SecondaryScriptPolar.hpp"

// 0x45D890.
// The script interpreter owns a second copy of the inline x87 polar setter;
// its only caller is the interpreter's polar instruction.
void SecondaryScriptPolarVector::SetPolar(float angle, float magnitude)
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
