#include "SecondaryIntegerPair.hpp"

// Independent operands preserve possible aliasing in the dead inline copy.
extern "C" __declspec(dllexport) void __stdcall SecondaryIntegerPairAddProbe(
    SecondaryIntegerPair *destination, const SecondaryIntegerPair *offset)
{
    *destination += *offset;
}
