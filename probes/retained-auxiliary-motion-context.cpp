#include "SecondaryActorRuntime.hpp"

void __stdcall AdvanceRetainedAuxiliaryMotion(SecondaryMotionView *);
int __stdcall UpdateRetainedAuxiliaryMotion(AnimationVmView *);
int __stdcall InstallRetainedAuxiliaryMotion(AnimationVmView *, const SecondaryMotionView *);

extern "C" int __stdcall RetainedAuxiliaryMotionProbe(AnimationVmView *vm,
    SecondaryMotionView *motion, const SecondaryMotionView *initial)
{
    AdvanceRetainedAuxiliaryMotion(motion);
    InstallRetainedAuxiliaryMotion(vm, initial);
    return UpdateRetainedAuxiliaryMotion(vm);
}
