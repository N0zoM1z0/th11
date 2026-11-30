#pragma once

#include <stddef.h>

struct RuntimeFrameDelay
{
    int maximum;
    int milliseconds;
    int growingFrames;
};

struct RuntimeFramePacingView
{
    unsigned char unknown00[0x40];
    double frameStart;
    unsigned char unknown48[0x60 - 0x48];
    double lastPresent;
    double beforePresent;
    unsigned int unknown70;
    int requestedWait;
    int delayMode;
    RuntimeFrameDelay delays[4];

    void PresentAdaptive();
};

typedef char RuntimeFrameWaitOffset[(offsetof(RuntimeFramePacingView, requestedWait) == 0x74) ? 1 : -1];
typedef char RuntimeFrameModeOffset[(offsetof(RuntimeFramePacingView, delayMode) == 0x78) ? 1 : -1];
typedef char RuntimeFrameDelaysOffset[(offsetof(RuntimeFramePacingView, delays) == 0x7c) ? 1 : -1];

void __cdecl SuspendRuntimePowerSaving();
void __cdecl RestoreRuntimePowerSaving();
void __cdecl SettleRuntimeFrameTiming();
