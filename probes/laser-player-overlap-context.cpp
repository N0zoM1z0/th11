#include "LaserPlayerOverlap.hpp"

extern "C" int __stdcall LaserPlayerOverlapProbe(const CameraVector *position,
    float angle, float width, float length)
{
    return ProbeLaserPlayerOverlap(position, angle, width, length);
}
