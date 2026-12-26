// Compile-only context: one self-recursive caller with independent inputs.
#include "AnimationExecution.hpp"

void __stdcall SetAnimationColorTween(AnimationVmView *vm, const AnimationColorTriple *initial, const AnimationColorTriple *target, int duration, unsigned char mode);

extern "C" int __stdcall SetAnimationColorTweenProbe(AnimationVmView *vm, const AnimationColorTriple *initial, const AnimationColorTriple *target, int duration, unsigned char mode, int ctxDepth)
{
    SetAnimationColorTween(vm, initial, target, duration, mode);
    int s = 0;
    if (ctxDepth) s += SetAnimationColorTweenProbe(vm, initial, target, duration, mode, ctxDepth - 1) * 3;
    return s + 1;
}
