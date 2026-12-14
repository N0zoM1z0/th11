#include "SecondarySpellStage.hpp"
#include "SecondaryActorRuntime.hpp"

void __stdcall SettleRetainedSpellTimeIfPresent()
{
    if (g_MeshEffectSpell)
        SettleSecondarySpellStageTime();
}
