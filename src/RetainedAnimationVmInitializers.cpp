#include "AnimationVm.hpp"

// Retained physical duration setters. The nominal owners of equal-sized
// vector and scalar entries are not independently established.

void __stdcall ClearRetainedStageVectorTween(StageVectorTween *self)
{
    self->duration = 0;
}

void __stdcall ClearRetainedFloatPairTween(AnimationFloatPairTween *self)
{
    self->duration = 0;
}

void __stdcall ClearRetainedIntVectorTween(AnimationIntVectorTween *self)
{
    self->duration = 0;
}

void __stdcall ClearRetainedIntScalarTween(AnimationIntScalarTween *self)
{
    self->duration = 0;
}

void __stdcall ClearRetainedFloatScalarTween(AnimationFloatScalarTween *self)
{
    self->duration = 0;
}

void __stdcall ResetRetainedAnimationVmNode(AnimationVmNode *self, AnimationVmView *owner)
{
    self->vm = owner;
    self->next = 0;
    self->previous = 0;
}
