#include "Camera.hpp"

float __stdcall BulletPlaneLengthSquared(const CameraVector *vector);

extern "C" float __stdcall BulletPlaneLengthSquaredProbe(const CameraVector *vector)
{
    return BulletPlaneLengthSquared(vector);
}
