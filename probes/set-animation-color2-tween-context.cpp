// Compile-only context: one self-recursive caller with independent inputs.
#include "AnimationExecution.hpp"

void __stdcall SetAnimationColor2Tween(AnimationVmView *vm, const AnimationColorTriple *initial, const AnimationColorTriple *target, int duration, unsigned char mode);

extern "C" int __stdcall SetAnimationColor2TweenProbe(AnimationVmView *vm, const AnimationColorTriple *initial, const AnimationColorTriple *target, int duration, unsigned char mode, int ctxDepth)
{
    SetAnimationColor2Tween(vm, initial, target, duration, mode);
    int s = 0;
    if (ctxDepth) s += SetAnimationColor2TweenProbe(vm, initial, target, duration, mode, ctxDepth - 1) * 3;
    return s + 1;
}
