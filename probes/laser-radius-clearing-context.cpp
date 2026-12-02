#include "LaserRadiusClearing.hpp"

extern "C" int __stdcall LaserRadiusClearingProbe(LaserLineRadiusClearView *line,
    const CameraVector *center, float radius, int effects, int respectProtection)
{
    return line->ClearRadius(center, radius, effects, respectProtection);
}
