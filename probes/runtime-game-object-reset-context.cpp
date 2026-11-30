#include "RuntimeGameObjectReset.hpp"

extern "C" int __stdcall RuntimeGameObjectResetProbe(LaserDataInf *laser)
{
    UnlinkRuntimeGameLaser(laser);
    ReleaseSecondaryGameplayObjects();
    return ResetRuntimeGameMasterState();
}
