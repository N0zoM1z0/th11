#include "AnimationVm.hpp"

void __stdcall SwitchAnimationVmScript(AnimationFileView *file, int scriptId, AnimationVmView *vm);

extern "C" void __stdcall AnimationVmScriptSwitchProbe(AnimationFileView *file,
    int scriptId, AnimationVmView *vm)
{
    SwitchAnimationVmScript(file, scriptId, vm);
}
