// Compile-only context: one caller with independent inputs.
#include "SecondaryHostBulletEffects.hpp"
#include "BulletCommands.hpp"
#include "SecondaryClearing.hpp"
#include "PerspectiveCamera.hpp"

int __fastcall UpdateSecondaryBulletBeamField(SecondaryActorStateView *self);

extern "C" int __stdcall SecondaryHostBulletBeamFieldProbe(SecondaryActorStateView *self)
{
    return (int)(UpdateSecondaryBulletBeamField(self));
}
