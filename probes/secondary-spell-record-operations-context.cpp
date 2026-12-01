#include "SecondarySpellRecordOperations.hpp"

// Compile-only caller: each reconstructed operation receives independent inputs.
extern "C" unsigned int __stdcall SpellRecordAccessorsProbe(
    SecondarySpellStageView *stage, int seconds, int hundredths,
    SecondaryActorManagerView *actor, void *statistics, int index)
{
    SetSecondarySpellRecordCode(stage, seconds, hundredths);
    return reinterpret_cast<unsigned int>(SecondaryActorWorldPosition(actor)) ^
        reinterpret_cast<unsigned int>(SecondarySpellStatisticsGroup(statistics, index));
}
