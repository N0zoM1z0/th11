#pragma once
#include "Laser.hpp"

// Member views of the derived slot-5 implementations. No new object storage.
struct LaserLineClearView : LaserLineInf
{
    int ClearBeam(int generateDrops, int respectProtection);
};
struct LaserInfiniteClearView : LaserInfiniteInf
{
    int ClearBeam(int generateDrops, int respectProtection);
};
