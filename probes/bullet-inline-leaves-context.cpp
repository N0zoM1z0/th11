#include "BulletInlineLeaves.hpp"
extern "C" float __stdcall BulletInlineLeavesProbe(AnimationVmView *vm, CameraVector *left, const CameraVector *right)
{
    ClearBulletVmBlendMode(vm);
    SetBulletVmAdditiveBlend(vm);
    SignalBulletVmEvent2(vm);
    SubtractBulletVector(left, right);
    return BulletPlaneDistanceSquared(left, right);
}
