// Compile-only context: one caller with independent inputs.
#include "SecondaryHostCircularSampling.hpp"
#include "SecondaryActorRuntime.hpp"
#include "AnimationVmFactory.hpp"
#include "StageMesh.hpp"
#include "AngleMath.hpp"
#include "SecondaryPlayerController.hpp"

int __stdcall CheckSecondaryOrientedFieldCollision(const CameraVector *position, float angle, float height, float width);

extern "C" int __stdcall CheckSecondaryOrientedFieldCollisionProbe(const CameraVector *position, float angle, float height, float width)
{
    return (int)(CheckSecondaryOrientedFieldCollision(position, angle, height, width));
}
