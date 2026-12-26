// Compile-only context: one self-recursive caller with independent inputs.
#include "LaserInfiniteRectangleClearing.hpp"
#include "AnimationVm.hpp"
#include "AnimationVmId.hpp"
#include "SecondaryPlayerController.hpp"
#include "SecondaryViewport428850.hpp"
#include "LaserInitialPolarVector.hpp"
#include "LaserLineSpawn.hpp"

extern "C" int __stdcall LaserInfiniteRectangleClearProbe(LaserInfiniteRectangleClearView *ctxSelf, const CameraVector *center, const CameraVector *size, int generateDrops, int respectProtection, int *ctxOpen, int ctxDepth)
{
    int s = 0;
    for (; ctxDepth; --ctxDepth)
    {
        s += (int)(ctxSelf->ClearRectangle(center, size, generateDrops, respectProtection));
    }
    if (ctxOpen)
    {
        SpawnSecondaryPlayerDrop((SecondaryControllerDropManager *)ctxOpen[0], *(int *)(ctxOpen + 1), (const CameraVector *)ctxOpen[2], *(unsigned int *)(ctxOpen + 3), *(float *)(ctxOpen + 4), *(float *)(ctxOpen + 5));
    }

    return s + 1;
}
