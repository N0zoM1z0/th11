#include "RuntimeFramePacing.hpp"
#include "FrameClock.hpp"

extern "C" double __stdcall RuntimeFramePacingProbe(RuntimeFramePacingView *frame)
{
    SuspendRuntimePowerSaving();
    frame->PresentAdaptive();
    SettleRuntimeFrameTiming();
    RestoreRuntimePowerSaving();
    return GetFrameClockSeconds();
}
