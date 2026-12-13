#include "Camera.hpp"
void __stdcall CalculateStageMeshUv(const CameraVector *point, float *u, float *v);

extern "C" void __stdcall StageMeshCoordinateProbe(const CameraVector *point, float *u, float *v)
{
    CalculateStageMeshUv(point, u, v);
}
