#include "SecondaryHostBulletConversion.hpp"

typedef int (__fastcall *SecondaryBulletConversionCallback)(SecondaryActorStateView *);

extern "C" SecondaryBulletConversionCallback __stdcall SecondaryBulletConversionProbe()
{
    return UpdateSecondaryBulletRadialConversion;
}

extern "C" SecondaryBulletConversionCallback __stdcall SecondaryBulletAngularConversionProbe()
{
    return UpdateSecondaryBulletAngularConversion;
}
