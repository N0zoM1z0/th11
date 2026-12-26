// Compile-only context: one self-recursive caller with independent inputs.
#include "SecondaryActorState.hpp"
#include "SecondaryPlayerController.hpp"
#include "SecondaryEffectPolar.hpp"
#include "Random.hpp"
#include "AngleMath.hpp"

void __stdcall EmitSecondaryActorEffects(SecondaryActorEffectView *effect, const CameraVector *origin);

extern "C" int __stdcall EmitSecondaryActorEffectsProbe(SecondaryActorEffectView *effect, const CameraVector *origin, int *ctxOpen, int ctxDepth)
{
    EmitSecondaryActorEffects(effect, origin);
    int s = 0;
    if (ctxOpen)
    {
        RandomNext32((RandomStateView *)ctxOpen[0]);
        SpawnSecondaryPlayerDrop((SecondaryControllerDropManager *)ctxOpen[0], *(int *)(ctxOpen + 1), (const CameraVector *)ctxOpen[2], *(unsigned int *)(ctxOpen + 3), *(float *)(ctxOpen + 4), *(float *)(ctxOpen + 5));
        NormalizeAngle(*(float *)(ctxOpen + 0));
    }
    if (ctxDepth) s += EmitSecondaryActorEffectsProbe(effect, origin, ctxOpen, ctxDepth - 1) * 3;
    return s + 1;
}
