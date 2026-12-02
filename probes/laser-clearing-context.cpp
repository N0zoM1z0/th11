#include "LaserClearing.hpp"

extern "C" int __stdcall LaserClearingProbe(LaserLineClearView *line,
    LaserInfiniteClearView *infinite, int generateDrops, int respectProtection, int kind)
{
    if (kind) return infinite->ClearBeam(generateDrops, respectProtection);
    return line->ClearBeam(generateDrops, respectProtection);
}
