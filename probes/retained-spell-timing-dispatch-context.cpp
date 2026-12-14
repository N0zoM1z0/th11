#include "SecondarySpellStage.hpp"

void __stdcall SettleRetainedSpellTimeIfPresent();

extern "C" void __stdcall RetainedSpellTimingDispatchProbe(int conditional)
{
    if (conditional)
        SettleRetainedSpellTimeIfPresent();
    else
        SettleSecondarySpellStageTime();
}
