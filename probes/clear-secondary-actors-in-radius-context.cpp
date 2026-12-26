// Compile-only context: one self-recursive caller with independent inputs.
#include "SecondaryClearing.hpp"
#include "MeshEffects.hpp"

void __stdcall ClearSecondaryActorsInRadius(const CameraVector *position, float radius, int effects);

extern "C" int __stdcall ClearSecondaryActorsInRadiusProbe(const CameraVector *position, float radius, int effects, int *ctxOpen, int ctxDepth)
{
    ClearSecondaryActorsInRadius(position, radius, effects);
    int s = 0;
    if (ctxOpen)
    {
        SpawnSecondaryPlayerDrop((SecondaryControllerDropManager *)ctxOpen[0], *(int *)(ctxOpen + 1), (const CameraVector *)ctxOpen[2], *(unsigned int *)(ctxOpen + 3), *(float *)(ctxOpen + 4), *(float *)(ctxOpen + 5));
    }
    if (ctxDepth) s += ClearSecondaryActorsInRadiusProbe(position, radius, effects, ctxOpen, ctxDepth - 1) * 3;
    return s + 1;
}
