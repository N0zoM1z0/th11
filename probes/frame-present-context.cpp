#include "FrameLoop.hpp"
#include "FrameClock.hpp"

extern "C" double __stdcall FramePresentProbe(FrameLoopView *frame, FrameLoopView *other)
{
    frame->PresentFrame();
    other->PresentFrame();
    return GetFrameClockSeconds();
}
