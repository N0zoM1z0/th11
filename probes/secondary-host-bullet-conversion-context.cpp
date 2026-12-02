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

extern "C" SecondaryBulletConversionCallback __stdcall SecondaryBulletFieldVmEvent3Probe()
{
    return QueueSecondaryBulletFieldVmEvent3;
}

extern "C" SecondaryBulletConversionCallback __stdcall SecondaryBulletFieldVmEvent2Probe()
{
    return ExecuteSecondaryBulletFieldVmEvent2;
}
