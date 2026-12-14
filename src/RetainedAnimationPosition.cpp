#include "AnimationVm.hpp"

// Both component-wise additions round to a stored float vector before
// the next operation. These are the same three physical ANM position
// fields used by the stage mode-4 effect and secondary damage sampler.
namespace
{
__forceinline CameraVector AddPosition(const CameraVector &left, const CameraVector &right)
{
    CameraVector result = {left.x + right.x, left.y + right.y, left.z + right.z};
    return result;
}
}
CameraVector *__stdcall SumRetainedAnimationPosition(const AnimationVmView *self, CameraVector *output)
{
    CameraVector result = AddPosition(AddPosition(self->position, self->translation), self->otherPosition);
    *output = result;
    return output;
}

float __stdcall ReadRetainedAnimationScaleY(const AnimationVmView *self)
{
    return self->scale.y;
}
