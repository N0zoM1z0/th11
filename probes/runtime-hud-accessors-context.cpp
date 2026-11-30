#include "RuntimeHudAccessors.hpp"

extern "C" unsigned int __stdcall RuntimeHudAccessorsProbe(int kind, float x, float y)
{
    switch (kind)
    {
    case 0: return RuntimeHudStageExtraScore();
    case 1: return RuntimeHudReplayFlag2();
    case 2: SetRuntimeHudReplayFlag2(); return 0;
    case 3: AdvanceRuntimeHudStageSelection(); return 0;
    case 4: return RuntimeHudCollisionHundreds();
    case 5: return RuntimeHudPowerUnit();
    case 6: return RuntimeHudPowerLevel();
    case 7: return RuntimeHudPowerLevelAlternate();
    case 8: return RuntimeHudGaugePercent();
    case 9: return RuntimeHudGaugePercentUncapped();
    case 10: return RuntimeHudReplayMode();
    case 11: return RuntimeHudReplayHeaderFlag();
    default: SetRuntimeHudAsciiScale(x, y); return 0;
    }
}
