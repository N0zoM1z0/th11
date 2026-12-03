#include "Laser.hpp"

// 0x4248B0: copy the entire line-laser request and return the destination.
LaserLineParams &__stdcall CopyLaserLineParams(LaserLineParams &destination,
    const LaserLineParams &source)
{
    return destination = source;
}
