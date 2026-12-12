#pragma once
#include <stddef.h>

// The angle adjustment reads this prefix of the host actor state.
struct LaserAimStepView
{
    unsigned char unknown000[0x134];
    float angleStep;
};
typedef char LaserAimStepOffset[(offsetof(LaserAimStepView, angleStep) == 0x134) ? 1 : -1];

struct SecondaryActorStateView;
int __fastcall UpdateWaitingInfiniteLaserAim(SecondaryActorStateView *self);
