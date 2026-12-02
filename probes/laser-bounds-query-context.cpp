#include "LaserBoundsQuery.hpp"

extern "C" int __stdcall LaserBoundsQueryProbe(LaserLineBoundsQueryView *line,
    LaserInfiniteBoundsQueryView *infinite, const CameraVector *point, float radius, int kind)
{
    if (kind) return infinite->ProbeCircle(point, radius);
    return line->ProbeCircle(point, radius);
}
