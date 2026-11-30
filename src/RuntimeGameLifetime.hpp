#pragma once

#include "GameInf.hpp"

GameInf *__stdcall CreateRuntimeGame(int mode);
void __cdecl DeleteRuntimeGame();
int __cdecl StartRuntimeGameThread();
int __cdecl RuntimeGameThreadEntry();

// Reviewed scene initialization and cleanup boundaries.
int __cdecl InitializeRuntimeGameScene();
void __stdcall DestroyRuntimeGameScene(GameInf *self);
