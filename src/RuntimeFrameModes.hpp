#pragma once
#include <stddef.h>

// Observed frame-prefix fields; the original nominal owner remains unknown.
struct RuntimeFrameScheduleView
{
    unsigned char unknown00[0x14];
    signed char skippedFrames;
    unsigned char unknown15[0x40 - 0x15];
    double frameStart, previousStart, nextFrame;
};
typedef char ScheduleSkipOffset[(offsetof(RuntimeFrameScheduleView, skippedFrames) == 0x14) ? 1 : -1];
typedef char ScheduleStartOffset[(offsetof(RuntimeFrameScheduleView, frameStart) == 0x40) ? 1 : -1];
typedef char SchedulePreviousOffset[(offsetof(RuntimeFrameScheduleView, previousStart) == 0x48) ? 1 : -1];
typedef char ScheduleNextFrameOffset[(offsetof(RuntimeFrameScheduleView, nextFrame) == 0x50) ? 1 : -1];
extern unsigned int g_FrameScheduleFlags;

int __stdcall RunAdaptiveFrame(RuntimeFrameScheduleView *self);
int __stdcall RunFixedRateFrame(RuntimeFrameScheduleView *self);
