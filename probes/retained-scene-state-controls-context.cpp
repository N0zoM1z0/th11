#include "SecondaryGameplay.hpp"
#include "Random.hpp"
void __stdcall ResumeRetainedGameplayChains(SecondaryGameplayChainsView *);
unsigned int __cdecl ReadRetainedSpellFlag3();
unsigned int __cdecl RetainedSecondaryStageCompleted();
void __fastcall WriteRetainedPlayerFlag2(unsigned int);
unsigned int __stdcall RetainedRandomRemainder(RandomStateView *, unsigned int);
extern "C" unsigned int __stdcall RetainedSceneStateControlsProbe(SecondaryGameplayChainsView *chains,
    RandomStateView *random, unsigned int value, int operation)
{
    switch (operation)
    {
    case 0: ResumeRetainedGameplayChains(chains); break;
    case 1: return ReadRetainedSpellFlag3();
    case 2: return RetainedSecondaryStageCompleted();
    case 3: WriteRetainedPlayerFlag2(value); break;
    case 4: return RetainedRandomRemainder(random, value);
    case 5: return RandomNext32(random);
    }
    return 0;
}
