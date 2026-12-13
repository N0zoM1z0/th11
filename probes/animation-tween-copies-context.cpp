#include "AnimationTweenTypes.hpp"

void __stdcall CopyAnimationTweenControl1(AnimationIntVectorTween *, const AnimationIntVector *);
void __stdcall CopyAnimationTweenControl2(AnimationIntVectorTween *, const AnimationIntVector *);
void __stdcall CopyAnimationTweenVector(AnimationIntVector *, const AnimationIntVector *);
void __stdcall CopyAnimationTweenTarget(AnimationIntVectorTween *, const AnimationIntVector *);
void __stdcall ResetAnimationIntVectorTweenTimeCopy(AnimationIntVectorTween *);
void __stdcall ResetAnimationScalarTweenTimeCopy(AnimationScalarTweenTimeView *);

extern "C" __declspec(dllexport) void __stdcall AnimationTweenCopiesProbe(
    AnimationIntVectorTween *tween, const AnimationIntVector *value,
    AnimationIntVector *output, AnimationScalarTweenTimeView *scalar, int operation)
{
    switch (operation)
    {
    case 0: CopyAnimationTweenControl1(tween, value); break;
    case 1: CopyAnimationTweenControl2(tween, value); break;
    case 2: CopyAnimationTweenVector(output, value); break;
    case 3: CopyAnimationTweenTarget(tween, value); break;
    case 4: ResetAnimationIntVectorTweenTimeCopy(tween); break;
    case 5: ResetAnimationScalarTweenTimeCopy(scalar); break;
    }
}
