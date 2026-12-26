// Compile-only context: one self-recursive caller with independent inputs.
#include "SecondaryClearing.hpp"
#include "SecondaryActorRuntime.hpp"
#include "SecondaryPattern.hpp"
#include "AngleMath.hpp"
#include "BulletBoundary.hpp"

int __stdcall CullStageAuxiliaryActorsInRadius( const CameraVector *center, float radius, int effects);

void __stdcall ClearSecondaryActorsForSceneRadius( const CameraVector *center, float radius, int effects);

extern "C" int __stdcall AuxiliarySceneRadiusFrontierProbe(const CameraVector *center, float radius, int effects, int *ctxOpen, int ctxDepth)
{
    int s = 0;
    for (; ctxDepth; --ctxDepth)
    {
        s += (int)(CullStageAuxiliaryActorsInRadius(center, radius, effects));
    }
    if (ctxOpen)
    {
        ClearSceneProjectile((SceneClearProjectileView *)ctxOpen[0]);
        SceneClearOutside((const CameraVector *)ctxOpen[0], *(float *)(ctxOpen + 1), *(float *)(ctxOpen + 2));
        NormalizeAngle(*(float *)(ctxOpen + 0));
        SpawnSecondaryProjectile((SecondaryDamageReferencesView *)ctxOpen[0], (SecondaryProjectileParameters *)ctxOpen[1], (const CameraVector *)ctxOpen[2], *(unsigned int *)(ctxOpen + 3));
        SpawnSecondaryPlayerDrop((SecondaryControllerDropManager *)ctxOpen[0], *(int *)(ctxOpen + 1), (const CameraVector *)ctxOpen[2], *(unsigned int *)(ctxOpen + 3), *(float *)(ctxOpen + 4), *(float *)(ctxOpen + 5));
        ClearSecondaryActorsForSceneRadius((const CameraVector *)ctxOpen[0], *(float *)(ctxOpen + 1), *(int *)(ctxOpen + 2));
    }

    return s + 1;
}
