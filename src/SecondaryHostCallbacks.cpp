#include "LaserAimAdjustment.hpp"
#include "SecondaryHostBulletConversion.hpp"
#include "SecondaryHostBulletEffects.hpp"
#include "SecondaryHostMarkedActions.hpp"

int __fastcall SpawnSecondaryActorsFromBullets(SecondaryActorStateView *self);

typedef int (__fastcall *SecondaryHostCallback)(SecondaryActorStateView *self);

// The general hook table at 0x4A3D64. Slot zero clears the installed hook.
SecondaryHostCallback g_SecondaryHostCallbacks[] = {
    0,
    UpdateWaitingInfiniteLaserAim,
    DamageSecondaryMarkedHosts,
    ActivateSecondaryMarkedHosts,
    ReleaseSecondaryMarkedHosts,
    UpdateSecondaryBulletReversalField,
    SpawnSecondaryActorsFromBullets,
    UpdateSecondaryBulletBeamField,
    UpdateSecondaryBulletRelayField,
    QueueSecondaryBulletFieldVmEvent3,
    UpdateSecondaryBulletRadialConversion,
    ExecuteSecondaryBulletFieldVmEvent2,
    UpdateSecondaryBulletAngularConversion,
};
