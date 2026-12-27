// Compile-only context: one caller with independent inputs.
#include "SecondaryDamage.hpp"
#include "AnimationVmFactory.hpp"

int __stdcall SampleSecondaryActorDamage(const CameraVector *position, const float *extent);

extern "C" int __stdcall SampleSecondaryActorDamageProbe(const CameraVector *position, const float *extent)
{
    return (int)(SampleSecondaryActorDamage(position, extent));
}

// The target has further callers of both helpers with other argument values,
// so these parameters stay real instead of being folded into the callees.
int __stdcall SecondaryDamageElapsedCaller(const SecondaryDamageTimerView *time, int period)
{
    return time->Elapsed(period);
}

void __stdcall SecondaryDamageAllocateCaller(SecondaryDamageReferencesView *self,
    const CameraVector *position, float size, float growth, int duration, int damage)
{
    AllocateSecondaryDamageRegion(self, position, size, growth, duration, damage);
}
