#include "ItemActivation.hpp"

extern "C" int __stdcall ItemActivationProbe(SecondaryDropRecord *item,
    AnimationFileView *file, AnimationVmView *vm, int script)
{
    int result = ActivateSecondaryPlayerDrop(item);
    BindAnimationScript(file, script, vm);
    return result;
}
