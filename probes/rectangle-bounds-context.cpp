#include "Camera.hpp"
void __stdcall CalculateRectangleBounds(const CameraVector *center,
    const CameraVector *size, CameraVector *minimum, CameraVector *maximum);
extern "C" void __stdcall RectangleBoundsProbe(const CameraVector *center,
    const CameraVector *size, CameraVector *minimum, CameraVector *maximum)
{
    CalculateRectangleBounds(center, size, minimum, maximum);
}
