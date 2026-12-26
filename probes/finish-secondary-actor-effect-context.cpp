// Compile-only context: one self-recursive caller with independent inputs.
#include "SecondaryActorState.hpp"
#include "SecondaryActorRuntime.hpp"
#include "SecondaryPlayerController.hpp"
#include "MeshEffects.hpp"

int __stdcall FinishSecondaryActorEffect(SecondaryActorManagerView *self);

void __stdcall EmitSecondaryActorEffects(SecondaryActorEffectView *effect, const CameraVector *origin);

extern "C" int __stdcall FinishSecondaryActorEffectProbe(SecondaryActorManagerView *self, int *ctxOpen, int ctxDepth)
{
    int s = (int)(FinishSecondaryActorEffect(self));
    if (ctxOpen)
    {
        QueueSecondaryActorSound(*(int *)(ctxOpen + 0), *(float *)(ctxOpen + 1));
        SpawnSecondaryPlayerDrop((SecondaryControllerDropManager *)ctxOpen[0], *(int *)(ctxOpen + 1), (const CameraVector *)ctxOpen[2], *(unsigned int *)(ctxOpen + 3), *(float *)(ctxOpen + 4), *(float *)(ctxOpen + 5));
        EmitSecondaryActorEffects((SecondaryActorEffectView *)ctxOpen[0], (const CameraVector *)ctxOpen[1]);
    }
    if (ctxDepth) s += FinishSecondaryActorEffectProbe(self, ctxOpen, ctxDepth - 1) * 3;
    return s + 1;
}
