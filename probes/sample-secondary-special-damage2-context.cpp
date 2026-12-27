// Compile-only context: one caller with independent inputs.
#include "SecondaryDamage.hpp"

int __stdcall SampleSecondarySpecialDamage2(SecondaryDamageEnemyView *self, const CameraVector *position);

extern "C" int __stdcall SampleSecondarySpecialDamage2Probe(SecondaryDamageEnemyView *self, const CameraVector *position)
{
    return (int)(SampleSecondarySpecialDamage2(self, position));
}
