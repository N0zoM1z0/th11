// Compile-only context: one self-recursive caller with independent inputs.
#include "LaserRadiusClearing.hpp"
#include "AnimationVm.hpp"
#include "AnimationVmId.hpp"
#include "SecondaryPlayerController.hpp"
#include "SecondaryPattern.hpp"
#include "AngleMath.hpp"
#include "LaserInitialPolarVector.hpp"
#include "LaserLineSpawn.hpp"

extern "C" int __stdcall LaserLineRadiusClearProbe(LaserLineRadiusClearView *ctxSelf, const CameraVector *center, float radius, int effects, int respectProtection, int *ctxOpen, int ctxDepth)
{
    int s = 0;
    for (; ctxDepth; --ctxDepth)
    {
        s += (int)(ctxSelf->ClearRadius(center, radius, effects, respectProtection));
    }
    if (ctxOpen)
    {
        SpawnSecondaryPlayerDrop((SecondaryControllerDropManager *)ctxOpen[0], *(int *)(ctxOpen + 1), (const CameraVector *)ctxOpen[2], *(unsigned int *)(ctxOpen + 3), *(float *)(ctxOpen + 4), *(float *)(ctxOpen + 5));
        NormalizeAngle(*(float *)(ctxOpen + 0));
        SpawnSecondaryProjectile((SecondaryDamageReferencesView *)ctxOpen[0], (SecondaryProjectileParameters *)ctxOpen[1], (const CameraVector *)ctxOpen[2], *(unsigned int *)(ctxOpen + 3));
    }

    return s + 1;
}
