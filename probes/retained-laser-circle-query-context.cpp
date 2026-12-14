#include "Laser.hpp"
int __stdcall QueryRetainedLaserCircles(LaserInf *, const CameraVector *, float);
extern "C" int __stdcall RetainedLaserCircleQueryProbe(LaserInf *manager,
    const CameraVector *point, float radius)
{
    return QueryRetainedLaserCircles(manager, point, radius);
}
