// Compile-only context: one self-recursive caller with independent inputs.
#include "MeshEffects.hpp"
#include "SecondaryActorRuntime.hpp"
#include "SecondaryPlayerController.hpp"
#include "AnimationVmFactory.hpp"
#include "StageMesh.hpp"

int __stdcall DrawSecondaryEffect(MeshEffectControllerView *self);

extern "C" int __stdcall DrawSecondaryEffectProbe(MeshEffectControllerView *self, int *ctxOpen, int ctxDepth)
{
    int s = 0;
    for (; ctxDepth; --ctxDepth)
    {
        s += (int)(DrawSecondaryEffect(self));
    }
    if (ctxOpen)
    {
        ClearSceneProjectilesInRadius((const CameraVector *)ctxOpen[0], *(float *)(ctxOpen + 1), *(int *)(ctxOpen + 2), *(int *)(ctxOpen + 3));
        ClearSecondaryObjectsInRadius((const CameraVector *)ctxOpen[0], *(float *)(ctxOpen + 1), *(int *)(ctxOpen + 2), *(int *)(ctxOpen + 3));
    }

    return s + 1;
}
