#include "AnimationTweenTypes.hpp"

// The retained integer scalar accessors beside the alpha-tween setup use
// integer copies, unlike the corresponding floating-point scalar entries.
void __stdcall SetRetainedIntScalarDuration(int duration, AnimationIntScalarTween *self)
{
    self->duration = duration;
}

void __stdcall SetRetainedIntScalarControl1(AnimationIntScalarTween *self, const int *value)
{
    self->control1 = *value;
}

void __stdcall SetRetainedIntScalarControl2(AnimationIntScalarTween *self, const int *value)
{
    self->control2 = *value;
}

void __stdcall SetRetainedIntScalarMode(AnimationIntScalarTween *self, int mode)
{
    self->mode = mode;
}

void __stdcall SetRetainedIntScalarInitial(AnimationIntScalarTween *self, const int *value)
{
    self->initial = *value;
}

void __stdcall SetRetainedIntScalarTarget(AnimationIntScalarTween *self, const int *value)
{
    self->target = *value;
}
