#include "Camera.hpp"

// Compute the two XY corners without altering the surrounding Z coordinates.
void __stdcall CalculateRectangleBounds(const CameraVector *center,
    const CameraVector *size, CameraVector *minimum, CameraVector *maximum)
{
    minimum->x = static_cast<float>(center->x - size->x * 0.5);
    minimum->y = static_cast<float>(center->y - size->y * 0.5);
    maximum->x = static_cast<float>(center->x + size->x * 0.5);
    maximum->y = static_cast<float>(size->y * 0.5 + center->y);
}
