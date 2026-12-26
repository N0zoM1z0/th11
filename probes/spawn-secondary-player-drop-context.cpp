// Compile-only context: one self-recursive caller with independent inputs.
#include "SecondaryPlayerDrop.hpp"
#include "MeshEffects.hpp"
#include "SecondaryPattern.hpp"

int __stdcall SpawnSecondaryPlayerDrop(SecondaryControllerDropManager *manager, int kind, const CameraVector *position, unsigned int color, float angle, float speed);

extern "C" int __stdcall SpawnSecondaryPlayerDropProbe(SecondaryControllerDropManager *manager, int kind, const CameraVector *position, unsigned int color, float angle, float speed, int *ctxOpen, int ctxDepth)
{
    int s = (int)(SpawnSecondaryPlayerDrop(manager, kind, position, color, angle, speed));
    if (ctxOpen)
    {
        ResetAnimationVm((AnimationVmView *)ctxOpen[0]);
        BindAnimationScript((AnimationFileView *)ctxOpen[0], (AnimationVmView *)ctxOpen[1], *(int *)(ctxOpen + 2));
    }
    if (ctxDepth) s += SpawnSecondaryPlayerDropProbe(manager, kind, position, color, angle, speed, ctxOpen, ctxDepth - 1) * 3;
    return s + 1;
}
