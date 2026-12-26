// Compile-only context: one self-recursive caller with independent inputs.
#include "LaserClearing.hpp"
#include "AnimationVm.hpp"
#include "AnimationVmId.hpp"
#include "SecondaryPlayerController.hpp"
#include "LaserInitialPolarVector.hpp"

extern "C" int __stdcall LaserLineClearProbe(LaserLineClearView *ctxSelf, int generateDrops, int respectProtection, int *ctxOpen, int ctxDepth)
{
    int s = 0;
    for (; ctxDepth; --ctxDepth)
    {
        s += (int)(ctxSelf->ClearBeam(generateDrops, respectProtection));
    }
    if (ctxOpen)
    {
        SpawnSecondaryPlayerDrop((SecondaryControllerDropManager *)ctxOpen[0], *(int *)(ctxOpen + 1), (const CameraVector *)ctxOpen[2], *(unsigned int *)(ctxOpen + 3), *(float *)(ctxOpen + 4), *(float *)(ctxOpen + 5));
    }

    return s + 1;
}
