// Compile-only context: one caller with independent inputs.
#include "SecondaryProjectile.hpp"

int __stdcall SampleSecondarySpecialDamage4(SecondaryDamageEnemyView *self, const CameraVector *position);

extern "C" int __stdcall SampleSecondarySpecialDamage4Probe(SecondaryDamageEnemyView *self, const CameraVector *position)
{
    return (int)(SampleSecondarySpecialDamage4(self, position));
}
