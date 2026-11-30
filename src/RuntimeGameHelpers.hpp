#pragma once

#include "GameInf.hpp"
#include "Camera.hpp"

struct RuntimeGameClockView
{
    unsigned char unknown000[0x54];
    int previous, current;
};

int __cdecl ResetRuntimeGameDrawCounters();
int __fastcall RuntimeGameDrawCallback(GameInf *self);
void __cdecl ClearRuntimeGameDrawCounters();
void __stdcall AdvanceRuntimeGameClock(RuntimeGameClockView *self);
char *__cdecl SetRuntimeGameProgramFilename(const char *filename);
CameraVector *__cdecl RuntimeGameScreenPosition(const CameraVector *position);
