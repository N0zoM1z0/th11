#include "LaserPlayerCollision.hpp"
#include "Laser.hpp"

extern "C" int __stdcall LaserPlayerCollisionProbe(const CameraVector *point,
    float angle, float width, float length, LaserLineInf *laser)
{
    return CheckLaserPlayerCollision(point, angle, width, length) + laser->LaserLineInf::Update();
}
