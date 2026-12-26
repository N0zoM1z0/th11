// Compile-only context: one self-recursive caller with independent inputs.
#include "SecondaryActorState.hpp"
#include "SecondaryPlayerController.hpp"
#include "SecondaryPattern.hpp"
#include "AngleMath.hpp"

void __stdcall ClearSecondaryActorsForSceneRadius( const CameraVector *center, float radius, int effects);

extern "C" int __stdcall AuxiliaryActorRadiusFrontierProbe(const CameraVector *center, float radius, int effects, int *ctxOpen, int ctxDepth)
{
    int s = 0;
    for (; ctxDepth; --ctxDepth)
    {
        ClearSecondaryActorsForSceneRadius(center, radius, effects);
    }
    if (ctxOpen)
    {
        NormalizeAngle(*(float *)(ctxOpen + 0));
        SpawnSecondaryProjectile((SecondaryDamageReferencesView *)ctxOpen[0], (SecondaryProjectileParameters *)ctxOpen[1], (const CameraVector *)ctxOpen[2], *(unsigned int *)(ctxOpen + 3));
        SpawnSecondaryPlayerDrop((SecondaryControllerDropManager *)ctxOpen[0], *(int *)(ctxOpen + 1), (const CameraVector *)ctxOpen[2], *(unsigned int *)(ctxOpen + 3), *(float *)(ctxOpen + 4), *(float *)(ctxOpen + 5));
    }

    return s + 1;
}
