#include "AnimationVm.hpp"

void __stdcall ClearRetainedStageVectorTween(StageVectorTween *);
extern "C" void __stdcall ClearRetainedStageVectorTweenProbe(StageVectorTween *self)
{
    ClearRetainedStageVectorTween(self);
}

void __stdcall ClearRetainedFloatPairTween(AnimationFloatPairTween *);
extern "C" void __stdcall ClearRetainedFloatPairTweenProbe(AnimationFloatPairTween *self)
{
    ClearRetainedFloatPairTween(self);
}

void __stdcall ClearRetainedIntVectorTween(AnimationIntVectorTween *);
extern "C" void __stdcall ClearRetainedIntVectorTweenProbe(AnimationIntVectorTween *self)
{
    ClearRetainedIntVectorTween(self);
}

void __stdcall ClearRetainedIntScalarTween(AnimationIntScalarTween *);
extern "C" void __stdcall ClearRetainedIntScalarTweenProbe(AnimationIntScalarTween *self)
{
    ClearRetainedIntScalarTween(self);
}

void __stdcall ClearRetainedFloatScalarTween(AnimationFloatScalarTween *);
extern "C" void __stdcall ClearRetainedFloatScalarTweenProbe(AnimationFloatScalarTween *self)
{
    ClearRetainedFloatScalarTween(self);
}

void __stdcall ResetRetainedAnimationVmNode(AnimationVmNode *, AnimationVmView *);
extern "C" void __stdcall ResetRetainedAnimationVmNodeProbe(AnimationVmNode *self, AnimationVmView *owner)
{
    ResetRetainedAnimationVmNode(self, owner);
}
