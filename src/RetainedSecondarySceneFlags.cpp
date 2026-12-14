#include "SecondaryActorRuntime.hpp"

int __cdecl RetainedEnemyIsActive()
{
    return SecondaryActorEnemy()->active != 0;
}

void __cdecl SetRetainedPlayerDamageMode()
{
    g_SecondaryActorReferences->damageMode = 1;
}

unsigned int __cdecl ReadRetainedPlayerSpecialFlag()
{
    return (g_SecondaryActorReferences->flags >> 2) & 1u;
}

unsigned int __cdecl ReadRetainedPlayerSpecialFlagCopy()
{
    return (g_SecondaryActorReferences->flags >> 2) & 1u;
}
