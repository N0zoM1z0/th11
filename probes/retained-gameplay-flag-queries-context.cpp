#include "GameInf.hpp"
#include "SecondaryActorRuntime.hpp"
#include "SecondaryDamage.hpp"
#include "SecondaryPattern.hpp"
#include "RuntimeGameHelpers.hpp"

int __stdcall DecreaseRetainedPowerClamped(int amount);
void __stdcall ResetRetainedGameClock(RuntimeGameClockView *clock);
unsigned int __stdcall ReadRetainedActorFlag5Clear(const SecondaryActorManagerView *actor);
unsigned int __stdcall ReadRetainedActorFlag0Clear(const SecondaryActorManagerView *actor);
int __stdcall ReadRetainedActorStateMask(const SecondaryActorStateView *state);
int __stdcall ReadRetainedActorManagerMask(const SecondaryActorManagerView *actor);
extern "C" unsigned int __stdcall RetainedGameplayFlagPublicProbe(int);

extern "C" unsigned int __stdcall RetainedGameplayFlagQueriesProbe(const SecondaryActorManagerView *actor, const SecondaryActorStateView *state, RuntimeGameClockView *clock, int amount, int operation)
{
    switch (operation)
    {
    case 5: return DecreaseRetainedPowerClamped(amount);
    case 6: ResetRetainedGameClock(clock); break;
    case 7: return ReadRetainedActorFlag5Clear(actor);
    case 8: return ReadRetainedActorFlag0Clear(actor);
    case 9: return ReadRetainedActorStateMask(state);
    case 10: return ReadRetainedActorManagerMask(actor);
    default: return RetainedGameplayFlagPublicProbe(operation);
    }
    return 0;
}
