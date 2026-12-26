// Compile-only context: one self-recursive caller with independent inputs.
#include "SecondaryActorState.hpp"
#include "SecondaryPlayerController.hpp"
#include "SecondaryActorViewport.hpp"

void __stdcall ClearSecondaryActorsInHorizontalBand( const CameraVector *center, float halfWidth, int effects);

extern "C" int __stdcall ClearSecondaryActorsInHorizontalBandProbe(const CameraVector *center, float halfWidth, int effects, int *ctxOpen, int ctxDepth)
{
    int s = 0;
    for (; ctxDepth; --ctxDepth)
    {
        ClearSecondaryActorsInHorizontalBand(center, halfWidth, effects);
    }
    if (ctxOpen)
    {
        SpawnSecondaryPlayerDrop((SecondaryControllerDropManager *)ctxOpen[0], *(int *)(ctxOpen + 1), (const CameraVector *)ctxOpen[2], *(unsigned int *)(ctxOpen + 3), *(float *)(ctxOpen + 4), *(float *)(ctxOpen + 5));
    }

    return s + 1;
}
