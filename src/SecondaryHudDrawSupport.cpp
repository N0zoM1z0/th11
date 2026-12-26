#include "SecondaryHudDraw.hpp"
#include "SecondaryActorRuntime.hpp"
#include <stdlib.h>

namespace
{
// Decode signed decimal digits with a single quotient/remainder operation.
inline void DivideEncodedTime(div_t &result, int value, const int &divisor)
{
    result.quot = value / divisor;
    result.rem = value % divisor;
}
}

void __stdcall DecodeSecondaryHudBestTime(int *seconds, int *hundredths)
{
    unsigned char *spell = reinterpret_cast<unsigned char *>(g_MeshEffectSpell);
    const int &encodedTime = *reinterpret_cast<int *>(spell + 0x90c);
    int encoded = encodedTime;
    div_t split, second, fraction;
    DivideEncodedTime(split, encoded, 100);
    DivideEncodedTime(second, split.quot, 100);
    DivideEncodedTime(second, second.rem + 34, 100);
    DivideEncodedTime(fraction, split.rem + 67, 100);
    if (encoded / 100000 - 22 != second.rem + fraction.rem)
    {
        *seconds = 999;
        *hundredths = 99;
        return;
    }
    // The success path reloads the encoded word from the captured spell.
    encoded = *reinterpret_cast<volatile int *>(spell + 0x90c);
    DivideEncodedTime(split, encoded, 100);
    DivideEncodedTime(second, split.quot, 100);
    DivideEncodedTime(second, second.rem + 34, 100);
    *seconds = second.rem;
    DivideEncodedTime(fraction, split.rem + 67, 100);
    *hundredths = fraction.rem;
}
