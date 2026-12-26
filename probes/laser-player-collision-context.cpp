// Compile-only context: one caller with independent inputs.
#include "LaserPlayerCollision.hpp"
#include "SecondaryActorRuntime.hpp"
#include "SecondaryPlayerController.hpp"

int __stdcall CheckLaserPlayerCollision(const CameraVector *position, float angle, float width, float length);

extern "C" int __stdcall LaserPlayerCollisionProbe(const CameraVector *position, float angle, float width, float length)
{
    return (int)(CheckLaserPlayerCollision(position, angle, width, length));
}
