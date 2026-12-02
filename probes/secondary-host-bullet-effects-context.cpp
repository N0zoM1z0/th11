#include "SecondaryHostBulletEffects.hpp"

typedef int (__fastcall *SecondaryHostBulletEffectCallback)(SecondaryActorStateView *);

extern "C" SecondaryHostBulletEffectCallback __stdcall SecondaryHostBulletEffectsProbe()
{
    return UpdateSecondaryBulletReversalField;
}

extern "C" SecondaryHostBulletEffectCallback __stdcall SecondaryHostBulletBeamProbe()
{
    return UpdateSecondaryBulletBeamField;
}

extern "C" SecondaryHostBulletEffectCallback __stdcall SecondaryHostBulletRelayProbe()
{
    return UpdateSecondaryBulletRelayField;
}
