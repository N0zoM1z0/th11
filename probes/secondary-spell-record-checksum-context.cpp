// Retain the checksum through its real time-settlement caller. Non-runnable.
#include "SecondarySpellStage.hpp"
extern "C" void __stdcall SpellRecordSettlementProbe()
{
    SettleSecondarySpellStageTime();
}
