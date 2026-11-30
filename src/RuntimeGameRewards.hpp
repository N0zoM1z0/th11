#pragma once

#include "SecondaryPlayerDeath.hpp"

void __stdcall ShowRuntimeGameReward(SecondaryActorHudView *hud, int kind, int value);
void __cdecl AddRuntimeGameLife();
void __cdecl AddRuntimeGameLifeFragment();
int __stdcall AddRuntimeGamePower(int amount);
