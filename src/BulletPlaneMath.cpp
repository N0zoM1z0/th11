#include "Camera.hpp"

float __stdcall BulletPlaneLengthSquared(const CameraVector *vector)
{
    float squared = vector->x * vector->x + vector->y * vector->y;
    return squared;
}
