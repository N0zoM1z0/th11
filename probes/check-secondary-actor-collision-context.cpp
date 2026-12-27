// Compile-only context: one caller with independent inputs.
#include "SecondaryDamage.hpp"
#include "AnimationVmFactory.hpp"

int __stdcall CheckSecondaryActorCollision(const CameraVector *position, float radius);

extern "C" int __stdcall CheckSecondaryActorCollisionProbe(const CameraVector *position, float radius)
{
    return (int)(CheckSecondaryActorCollision(position, radius));
}
