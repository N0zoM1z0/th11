// Compile-only context: one self-recursive caller with independent inputs.
#include "SecondaryPattern.hpp"
#include "AngleMath.hpp"
#include "Random.hpp"
#include "SecondaryMotionStep.hpp"

int __stdcall SpawnSecondaryProjectile(SecondaryDamageReferencesView *self, SecondaryProjectileParameters *parameters, const CameraVector *position, unsigned int context);

extern "C" int __stdcall SpawnSecondaryProjectileProbe(SecondaryDamageReferencesView *self, SecondaryProjectileParameters *parameters, const CameraVector *position, unsigned int context, int *ctxOpen, int ctxDepth)
{
    int s = (int)(SpawnSecondaryProjectile(self, parameters, position, context));
    if (ctxOpen)
    {
        RandomNext32((RandomStateView *)ctxOpen[0]);
        NormalizeAngle(*(float *)(ctxOpen + 0));
        CreateAnimationVmId((AnimationFileView *)ctxOpen[0], *(int *)(ctxOpen + 1), *(int *)(ctxOpen + 2));
        QueueSecondaryActorSound(*(int *)(ctxOpen + 0), *(float *)(ctxOpen + 1));
    }
    if (ctxDepth) s += SpawnSecondaryProjectileProbe(self, parameters, position, context, ctxOpen, ctxDepth - 1) * 3;
    return s + 1;
}
