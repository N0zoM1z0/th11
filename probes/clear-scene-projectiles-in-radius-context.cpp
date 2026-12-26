// Compile-only context: one self-recursive caller with independent inputs.
#include "SecondaryClearing.hpp"
#include "MeshEffects.hpp"

int __stdcall ClearSceneProjectilesInRadius(const CameraVector *position, float radius, int effects, int filter);

extern "C" int __stdcall ClearSceneProjectilesInRadiusProbe(const CameraVector *position, float radius, int effects, int filter, int *ctxOpen, int ctxDepth)
{
    int s = (int)(ClearSceneProjectilesInRadius(position, radius, effects, filter));
    if (ctxOpen)
    {
        ClearSceneProjectile((SceneClearProjectileView *)ctxOpen[0]);
        SceneClearOutside((const CameraVector *)ctxOpen[0], *(float *)(ctxOpen + 1), *(float *)(ctxOpen + 2));
        SpawnSecondaryPlayerDrop((SecondaryControllerDropManager *)ctxOpen[0], *(int *)(ctxOpen + 1), (const CameraVector *)ctxOpen[2], *(unsigned int *)(ctxOpen + 3), *(float *)(ctxOpen + 4), *(float *)(ctxOpen + 5));
        ClearSecondaryActorsInRadius((const CameraVector *)ctxOpen[0], *(float *)(ctxOpen + 1), *(int *)(ctxOpen + 2));
    }
    if (ctxDepth) s += ClearSceneProjectilesInRadiusProbe(position, radius, effects, filter, ctxOpen, ctxDepth - 1) * 3;
    return s + 1;
}
