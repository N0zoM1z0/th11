#include "Camera.hpp"

void __stdcall CalculateStageMeshUv(const CameraVector *point, float *u, float *v)
{
    *u = static_cast<float>(point->x / 640.0);
    *v = static_cast<float>(point->y / 480.0);
    if (*u < 0.0f)
        *u = 0.0f;
    if (*v < 0.0f)
        *v = 0.0f;
}
