#include "FrameClock.hpp"
#include <windows.h>
#include <mmsystem.h>

// Independent clock reader without the runtime critical-section protocol.
double __cdecl GetFrameClockSecondsUnlocked()
{
    double seconds;
    LARGE_INTEGER counter;
    if (g_FrameClockFrequency)
    {
        QueryPerformanceCounter(&counter);
        seconds = double(counter.QuadPart - g_FrameClockCounterBase) /
                  double(g_FrameClockFrequency);
    }
    else
        seconds = double(timeGetTime()) / 1000.0;

    if (g_FrameClockOrigin > seconds)
        g_FrameClockOrigin = seconds;
    return seconds - g_FrameClockOrigin;
}
