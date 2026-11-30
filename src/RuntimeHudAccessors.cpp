#include "RuntimeHudAccessors.hpp"
#include "SecondaryGameplay.hpp"
#include "SecondaryPattern.hpp"
#include "SecondaryReplayState.hpp"

extern unsigned int g_ReplayStageExtraScore, g_ReplayStatusMask, g_ReplayModeFlags;
extern unsigned char g_RuntimeStageSelections[];

// 0x41F410
unsigned int __cdecl RuntimeHudStageExtraScore()
{
    return g_ReplayStageExtraScore;
}

// 0x41F420 and0x41F430
int __cdecl RuntimeHudReplayFlag2()
{
    return (g_ReplayStatusMask >> 2) & 1;
}

void __cdecl SetRuntimeHudReplayFlag2()
{
    g_ReplayStatusMask |= 4;
}

// 0x41F450: advance through selection seven, then publish its64-byte record.
void __cdecl AdvanceRuntimeHudStageSelection()
{
    if (static_cast<int>(g_StageVariant) < 7) ++g_StageVariant;
    g_SecondaryGameplaySelectionEC8 = reinterpret_cast<SecondaryGameplaySelectionView *>(
        g_RuntimeStageSelections + g_StageVariant * 0x40);
}

// 0x41F4E0: signed division and an upper cap; negative values are retained.
int __cdecl RuntimeHudCollisionHundreds()
{
    int value = g_SecondaryCollisionCount / 100;
    if (value >= 899) value = 899;
    return value;
}

// 0x41F570,0x41F580 and0x41F590
int __cdecl RuntimeHudPowerUnit()
{
    return g_SecondaryPatternPowerUnit;
}

int __cdecl RuntimeHudPowerLevel()
{
    return g_SecondaryPatternPower / g_SecondaryPatternPowerUnit;
}

int __cdecl RuntimeHudPowerLevelAlternate()
{
    return g_SecondaryPatternPower / g_SecondaryPatternPowerUnit;
}

// 0x41F640 and0x41F680
int __cdecl RuntimeHudGaugePercent()
{
    int value = g_SecondaryHostSelectionState.gaugeValue014;
    if (value >= 10000) return 100;
    return static_cast<int>(static_cast<unsigned int>(value) * 100u) / 10000;
}

int __cdecl RuntimeHudGaugePercentUncapped()
{
    return static_cast<int>(static_cast<unsigned int>(g_SecondaryHostSelectionState.gaugeValue014)
        * 100u) / 10000;
}

// 0x41F6A0
unsigned int __cdecl RuntimeHudReplayMode()
{
    return g_ReplayModeFlags;
}

// 0x41F470
int __cdecl RuntimeHudReplayHeaderFlag()
{
    return static_cast<const unsigned char *>(g_SecondaryReplayCurrent->header)[10] & 1;
}

// 0x41F5C0
void __stdcall SetRuntimeHudAsciiScale(float x, float y)
{
    g_AsciiManager->scale[0] = x;
    g_AsciiManager->scale[1] = y;
}
