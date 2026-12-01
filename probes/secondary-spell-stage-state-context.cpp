// Retain the real callback graph and independent renderer/ID lookup inputs.
#include "SecondarySpellStageOwned.hpp"
#include "StageMesh.hpp"

extern "C" int __stdcall SpellStateRealLookupProbe(SecondarySpellStageOwned *stage,
    int operation, RenderBatchView *renderer, AnimationVmId id)
{
    int result;
    if (operation == 0) result = RegisterSecondarySpellStageChains(stage);
    else if (operation == 1) result = SecondarySpellUpdateCallback(stage);
    else result = SecondarySpellDrawCallback(stage);
    return result + (FindAnimationVmById(renderer, id) != 0);
}
