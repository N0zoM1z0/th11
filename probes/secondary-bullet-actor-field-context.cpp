#include "SecondaryActorInstructionAnimation.hpp"

int __fastcall SpawnSecondaryActorsFromBullets(SecondaryActorStateView *self);
typedef int (__fastcall *SecondaryBulletActorFieldCallback)(SecondaryActorStateView *);

extern "C" SecondaryBulletActorFieldCallback __stdcall SecondaryBulletActorFieldProbe(
    const char *script, const SecondaryHostSpawnArguments *arguments)
{
    if (script)
        CreateSecondaryHostActor(script, arguments);
    return SpawnSecondaryActorsFromBullets;
}
