#pragma once
#include <stddef.h>

// Observed prefix of the callback object; its original class remains open.
struct LaserAimStepView
{
    unsigned char unknown000[0x134];
    float angleStep;
};
typedef char LaserAimStepOffset[(offsetof(LaserAimStepView, angleStep) == 0x134) ? 1 : -1];

int __fastcall UpdateWaitingInfiniteLaserAim(const LaserAimStepView *step);
