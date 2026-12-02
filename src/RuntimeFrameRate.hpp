#pragma once
#include <stddef.h>

// Physical prefix of the timing owner consumed by its display callback.
struct RuntimeFrameRateView
{
    unsigned char unknown000[0x34];
    float fps;
};

typedef char RuntimeFrameRateFpsOffset[(offsetof(RuntimeFrameRateView, fps) == 0x34) ? 1 : -1];

int __stdcall DrawRuntimeFrameRate(const RuntimeFrameRateView *self);
