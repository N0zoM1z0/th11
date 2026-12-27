// Compile-only context: one caller with independent inputs.
#include "SecondaryProjectile.hpp"

int __stdcall SampleSecondarySpecialDamage3(SecondaryDamageEnemyView *self, const CameraVector *position, const float *extent);

extern "C" int __stdcall SampleSecondarySpecialDamage3Probe(SecondaryDamageEnemyView *self, const CameraVector *position, const float *extent)
{
    return (int)(SampleSecondarySpecialDamage3(self, position, extent));
}
