#include "SecondaryHostCircularSampling.hpp"

typedef int (__fastcall *SecondaryCircularHostCallback)(SecondaryActorStateView *);

extern "C" SecondaryCircularHostCallback __stdcall SecondaryHostArcDamageProbe()
{
    return SampleSecondaryHostArcDamage;
}

extern "C" SecondaryCircularHostCallback __stdcall SecondaryHostArcCollisionProbe()
{
    return SampleSecondaryHostArcCollision;
}

extern "C" int __stdcall SecondaryOrientedFieldProbe(const CameraVector *position,
    float angle, float height, float width)
{
    return CheckSecondaryOrientedFieldCollision(position, angle, height, width);
}
