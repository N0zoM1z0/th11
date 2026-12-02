#include "LaserPlayerCollision.hpp"
#include "Laser.hpp"

extern "C" __declspec(dllexport) int __fastcall LaserCollisionTailBoundary(
    const CameraVector *point, float angle, float width, float length)
{
    return CheckLaserPlayerCollision(point, angle, width, length);
}

extern "C" int __stdcall LaserPlayerCollisionProbe(const CameraVector *point,
    float angle, float width, float length, LaserLineInf *laser)
{
    return CheckLaserPlayerCollision(point, angle, width, length) + laser->LaserLineInf::Update();
}
