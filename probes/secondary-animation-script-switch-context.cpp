#include "SecondaryActorRuntime.hpp"
#include "AnimationVmFactory.hpp"

// The independent lookup keeps the renderer and by-value ID inputs live.
extern "C" void __stdcall AnimationIdScriptSwitchProbe(unsigned int *id, int script,
    RenderBatchView *renderer, AnimationVmId lookup)
{
    if (id)
        ChangeSecondaryAnimationScript(id, script);
    else
        FindAnimationVmById(renderer, lookup);
}
