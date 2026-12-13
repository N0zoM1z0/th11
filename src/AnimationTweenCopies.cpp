#include "AnimationTweenTypes.hpp"

// Distinct retained entries in the color/scalar tween neighborhood. The
// physical vector fields agree with the other independently recovered
// copies; original nominal template/class identity is not established.
void __stdcall CopyAnimationTweenControl1(AnimationIntVectorTween *self,
    const AnimationIntVector *value)
{
    self->control1 = *value;
}

void __stdcall CopyAnimationTweenControl2(AnimationIntVectorTween *self,
    const AnimationIntVector *value)
{
    self->control2 = *value;
}

void __stdcall CopyAnimationTweenVector(AnimationIntVector *output,
    const AnimationIntVector *value)
{
    *output = *value;
}

void __stdcall CopyAnimationTweenTarget(AnimationIntVectorTween *self,
    const AnimationIntVector *value)
{
    self->target = *value;
}

void __stdcall ResetAnimationIntVectorTweenTimeCopy(AnimationIntVectorTween *self)
{
    self->time.SetFrame(-1);
}

void __stdcall ResetAnimationScalarTweenTimeCopy(AnimationScalarTweenTimeView *self)
{
    self->time.SetFrame(-1);
}
