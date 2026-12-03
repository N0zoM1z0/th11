#include "Laser.hpp"

LaserLineParams &__stdcall CopyLaserLineParams(LaserLineParams &destination,
    const LaserLineParams &source);

extern "C" LaserLineParams *__stdcall LaserLineParamsCopyProbe(LaserLineParams *destination,
    const LaserLineParams *source)
{
    return &CopyLaserLineParams(*destination, *source);
}
