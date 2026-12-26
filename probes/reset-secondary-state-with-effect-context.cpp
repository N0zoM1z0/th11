// Compile-only context: one self-recursive caller with independent inputs.
#include "SecondaryActorInstructionControl.hpp"
#include "SecondaryPlayerController.hpp"

void __stdcall ResetSecondaryStateWithEffect(SecondaryActorEffectView *effect, const CameraVector *origin);

void __stdcall EmitSecondaryActorEffects(SecondaryActorEffectView *effect, const CameraVector *origin);

extern "C" int __stdcall ResetSecondaryStateWithEffectProbe(SecondaryActorEffectView *effect, const CameraVector *origin, int *ctxOpen, int ctxDepth)
{
    ResetSecondaryStateWithEffect(effect, origin);
    int s = 0;
    if (ctxOpen)
    {
        SpawnSecondaryPlayerDrop((SecondaryControllerDropManager *)ctxOpen[0], *(int *)(ctxOpen + 1), (const CameraVector *)ctxOpen[2], *(unsigned int *)(ctxOpen + 3), *(float *)(ctxOpen + 4), *(float *)(ctxOpen + 5));
        EmitSecondaryActorEffects((SecondaryActorEffectView *)ctxOpen[0], (const CameraVector *)ctxOpen[1]);
    }
    if (ctxDepth) s += ResetSecondaryStateWithEffectProbe(effect, origin, ctxOpen, ctxDepth - 1) * 3;
    return s + 1;
}
