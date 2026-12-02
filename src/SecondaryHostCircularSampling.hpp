#pragma once

#include "SecondaryActorState.hpp"

int __fastcall SampleSecondaryHostArcDamage(SecondaryActorStateView *self);
int __fastcall SampleSecondaryHostArcCollision(SecondaryActorStateView *self);
int __stdcall CheckSecondaryOrientedFieldCollision(const CameraVector *position,
    float angle, float height, float width);
