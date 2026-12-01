// Keep renderer and VM lookup inputs independent of the singleton. Non-runnable.
#include "SecondarySpellStage.hpp"
#include "AnimationImmediateDrawViews.hpp"
#include "StageMesh.hpp"

extern "C" int __stdcall SpellDrawDynamicProbe(SecondarySpellStageView *stage,
    RenderBatchView *renderer, AnimationVmView *vm, AnimationVmId id)
{
    int result = DrawSecondarySpellStage(stage);
    result += reinterpret_cast<ImmediateVmView *>(vm)->DrawByMode(renderer);
    return result + (FindAnimationVmById(renderer, id) != 0);
}
