#include "GameInf.hpp"
#include "SecondaryActorRuntime.hpp"
#include "SecondaryDamage.hpp"
#include "SecondaryPattern.hpp"
#include "RuntimeGameHelpers.hpp"

// Independent retained gameplay and actor-state operations.

unsigned int __cdecl ReadRetainedGameFlag2()
{
    return g_Game->flag2;
}

unsigned int __cdecl ReadRetainedGameDrawOrUpdateGate()
{
    return g_Game->flag0 | g_Game->flag2;
}

unsigned int __cdecl ReadRetainedGameFreezeTime()
{
    return g_Game->freezeTime;
}

SecondaryCollisionShapeView *__cdecl ReadRetainedPlayerCollisionShape()
{
    return reinterpret_cast<SecondaryCollisionReferencesView *>(g_SecondaryActorReferences)->shape;
}

void __cdecl DecreaseRetainedPowerUnit()
{
    g_SecondaryPatternPower -= g_SecondaryPatternPowerUnit;
}

int __stdcall DecreaseRetainedPowerClamped(int amount)
{
    g_SecondaryPatternPower -= amount;
    if (g_SecondaryPatternPower < 0) g_SecondaryPatternPower = 0;
    return 0;
}

void __stdcall ResetRetainedGameClock(RuntimeGameClockView *clock)
{
    clock->previous = 0;
    clock->current = 0;
}

unsigned int __stdcall ReadRetainedActorFlag5Clear(const SecondaryActorManagerView *actor)
{
    return ~(actor->state.flags >> 5) & 1u;
}

unsigned int __stdcall ReadRetainedActorFlag0Clear(const SecondaryActorManagerView *actor)
{
    return ~actor->state.flags & 1u;
}

int __stdcall ReadRetainedActorStateMask(const SecondaryActorStateView *state)
{
    unsigned int flags = state->flags;
    if ((flags & 0x21) || (flags & 0xc00000)) return 1;
    return 0;
}

int __stdcall ReadRetainedActorManagerMask(const SecondaryActorManagerView *actor)
{
    unsigned int flags = actor->state.flags;
    if ((flags & 0x21) || (flags & 0xc00000)) return 1;
    return 0;
}
