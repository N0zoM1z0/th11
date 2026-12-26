// Compile-only context: one self-recursive caller with independent inputs.
#include "Item.hpp"
#include "AnimationSpriteBinding.hpp"
#include "ChainRegistration.hpp"
#include "GameInf.hpp"
#include "AnimationImmediateDrawViews.hpp"
#include "SecondaryActorRuntime.hpp"
#include "SecondaryPlayerController.hpp"
#include "MainRuntime.hpp"

int __stdcall ConvertItemsToDrops(ItemInf *self);

extern "C" int __stdcall ConvertItemsToDropsProbe(ItemInf *self, int *ctxOpen, int ctxDepth)
{
    int s = (int)(ConvertItemsToDrops(self));
    if (ctxOpen)
    {
        SpawnSecondaryPlayerDrop((SecondaryControllerDropManager *)ctxOpen[0], *(int *)(ctxOpen + 1), (const CameraVector *)ctxOpen[2], *(unsigned int *)(ctxOpen + 3), *(float *)(ctxOpen + 4), *(float *)(ctxOpen + 5));
    }
    if (ctxDepth) s += ConvertItemsToDropsProbe(self, ctxOpen, ctxDepth - 1) * 3;
    return s + 1;
}
