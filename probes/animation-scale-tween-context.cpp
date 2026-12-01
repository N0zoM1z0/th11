#include "AnimationExecution.hpp"

extern "C" void __stdcall AnimationScaleTweenProbe(AnimationVmView *vm,
    const AnimationFloatPair *target, const AnimationFloatPair *initial,
    int duration, unsigned char mode)
{
    SetAnimationScaleTween(vm, initial, target, duration, mode);
}
