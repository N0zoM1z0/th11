#include "AnimationVm.hpp"

void __stdcall SignalAnimationVmArray(AnimationVmView *, int, short);
void __stdcall ExecuteAnimationVmArray(AnimationVmView *, int);
void __stdcall InitializeAnimationVmArray(AnimationFileView *, AnimationVmView *, int, int);

extern "C" void __stdcall AnimationVmArrayProbe(AnimationVmView *vm, AnimationFileView *file,
    int script, int count, short event)
{
    SignalAnimationVmArray(vm, count, event);
    ExecuteAnimationVmArray(vm, count);
    InitializeAnimationVmArray(file, vm, script, count);
}
