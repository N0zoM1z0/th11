// Compile-only context: one self-recursive caller with independent inputs.
#include "SecondaryClearing.hpp"
#include "SecondaryActorRuntime.hpp"

int __stdcall ClearStageAuxiliaryHorizontalBand( const CameraVector *center, float halfWidth, int effects);

void __stdcall ClearSecondaryActorsInHorizontalBand( const CameraVector *center, float halfWidth, int effects);

extern "C" int __stdcall ClearStageAuxiliaryHorizontalBandProbe(const CameraVector *center, float halfWidth, int effects, int *ctxOpen, int ctxDepth)
{
    int s = (int)(ClearStageAuxiliaryHorizontalBand(center, halfWidth, effects));
    if (ctxOpen)
    {
        ClearSceneProjectile((SceneClearProjectileView *)ctxOpen[0]);
        SceneClearOutside((const CameraVector *)ctxOpen[0], *(float *)(ctxOpen + 1), *(float *)(ctxOpen + 2));
        SpawnSecondaryPlayerDrop((SecondaryControllerDropManager *)ctxOpen[0], *(int *)(ctxOpen + 1), (const CameraVector *)ctxOpen[2], *(unsigned int *)(ctxOpen + 3), *(float *)(ctxOpen + 4), *(float *)(ctxOpen + 5));
        ClearSecondaryActorsInHorizontalBand((const CameraVector *)ctxOpen[0], *(float *)(ctxOpen + 1), *(int *)(ctxOpen + 2));
    }
    if (ctxDepth) s += ClearStageAuxiliaryHorizontalBandProbe(center, halfWidth, effects, ctxOpen, ctxDepth - 1) * 3;
    return s + 1;
}
