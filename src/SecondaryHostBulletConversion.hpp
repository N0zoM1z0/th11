#pragma once

#include "SecondaryActorState.hpp"

int __fastcall UpdateSecondaryBulletRadialConversion(SecondaryActorStateView *self);
int __fastcall UpdateSecondaryBulletAngularConversion(SecondaryActorStateView *self);

int __fastcall QueueSecondaryBulletFieldVmEvent3(SecondaryActorStateView *self);
int __fastcall ExecuteSecondaryBulletFieldVmEvent2(SecondaryActorStateView *self);
