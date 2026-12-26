// Compile-only context: one caller with independent inputs.
#include "LaserPlayerOverlap.hpp"
#include "SecondaryActorRuntime.hpp"
#include "SecondaryPlayerController.hpp"

int __stdcall ProbeLaserPlayerOverlap(const CameraVector *position, float angle, float width, float length);

extern "C" int __stdcall LaserPlayerOverlapProbe(const CameraVector *position, float angle, float width, float length)
{
    return (int)(ProbeLaserPlayerOverlap(position, angle, width, length));
}
