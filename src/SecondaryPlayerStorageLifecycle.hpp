#pragma once
#include "SecondaryPlayerController.hpp"
#include "StageResource.hpp"
#include "SecondaryPlayerEmitterPairConstructors.hpp"

struct PlayerStorageRegion
{
    StageTimerView time;
    unsigned char unknown014[0x6c - 0x14];
};
struct PlayerStorageEmitter
{
    unsigned char unknown000[0x1c];
    PlayerEmitterPolarPair polar[7];
    unsigned char unknown054[0x64 - 0x54];
    PlayerEmitterOffsetPair offset[7];
    unsigned char unknown09c[0xb8 - 0x9c];
    StageTimerView time;
    unsigned char unknown0cc[0xe4 - 0xcc];
};
struct PlayerStorageDamageRegion
{
    unsigned char unknown000[0x4c];
    StageTimerView time;
    unsigned char unknown060[0x74 - 0x60];
};
// Physical 0x8D24-byte owner; original nominal class identity is unknown.
struct SecondaryPlayerVmOwner
{
    unsigned char unknown000[0x14];
    StageEmbeddedVm primary, secondary;
    unsigned char unknown87c[0x930 - 0x87c];
    StageTimerView patternTime, stateTime, auxiliaryTime;
    PlayerStorageRegion regions[256];
    unsigned char unknown756c[4];
    PlayerStorageEmitter emitters[8];
    unsigned char unknown7c90[0x7c9c - 0x7c90];
    PlayerStorageDamageRegion damageRegions[33];
    unsigned char unknown8b90[0x8bb0 - 0x8b90];
    StageTimerView statusTime;
    unsigned char unknown8bc4[0x8d24 - 0x8bc4];
    SecondaryPlayerVmOwner();
    ~SecondaryPlayerVmOwner();
};
