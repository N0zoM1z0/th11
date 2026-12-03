#include "AnimationVm.hpp"

void __cdecl EnableSecondaryPlayerScriptOverride();
void __cdecl DisableSecondaryPlayerScriptOverride();

extern "C" void __stdcall SecondaryPlayerScriptOverrideProbe(AnimationFileView *file,
    int script, AnimationVmView *vm)
{
    if (file)
        BindAnimationScript(file, script, vm);
    else if (script)
        EnableSecondaryPlayerScriptOverride();
    else
        DisableSecondaryPlayerScriptOverride();
}
