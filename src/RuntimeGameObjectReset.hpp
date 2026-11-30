#pragma once

class LaserDataInf;

void __cdecl ReleaseSecondaryGameplayObjects();
void __stdcall UnlinkRuntimeGameLaser(LaserDataInf *laser);
int __cdecl ResetRuntimeGameMasterState();
