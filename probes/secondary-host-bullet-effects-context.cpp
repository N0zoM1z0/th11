#include "SecondaryHostBulletEffects.hpp"

typedef int (__fastcall *SecondaryHostBulletEffectCallback)(SecondaryActorStateView *);

extern "C" SecondaryHostBulletEffectCallback __stdcall SecondaryHostBulletEffectsProbe()
{
    return UpdateSecondaryBulletReversalField;
}
