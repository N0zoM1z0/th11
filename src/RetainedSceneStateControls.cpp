#include "SecondaryGameplay.hpp"
#include "SecondaryActorRuntime.hpp"
#include "StageResource.hpp"
#include "Random.hpp"

void __stdcall ResumeRetainedGameplayChains(SecondaryGameplayChainsView *self)
{
    if (self->update) self->update->flags &= ~2u;
    if (self->draw) self->draw->flags &= ~2u;
}

unsigned int __cdecl ReadRetainedSpellFlag3()
{
    return (SecondaryActorSpell()->flags >> 3) & 1u;
}

unsigned int __cdecl RetainedSecondaryStageCompleted()
{
    return (g_StageSecondary->flags2ff0 >> 3) & 1u;
}

void __fastcall WriteRetainedPlayerFlag2(unsigned int value)
{
    unsigned int &flags = g_SecondaryActorReferences->flags;
    flags = (flags & ~4u) | ((value & 1u) << 2);
}

unsigned int __stdcall RetainedRandomRemainder(RandomStateView *random, unsigned int divisor)
{
    return RandomNext32(random) % divisor;
}
