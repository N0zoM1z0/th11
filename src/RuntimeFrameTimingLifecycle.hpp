#pragma once
#include "RuntimeSessionRelease.hpp"

int __fastcall RuntimeFrameTimingDrawCallback(void *context);
int __stdcall RegisterRuntimeFrameTiming(RuntimeFrameTimingOwned *self);
RuntimeFrameTimingOwned *__cdecl CreateRuntimeFrameTiming();
