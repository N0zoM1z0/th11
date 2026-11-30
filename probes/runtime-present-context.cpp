#include "RuntimePresent.hpp"
#include "FrameClock.hpp"

extern "C" int __stdcall RuntimePresentProbe()
{
    PresentRuntimeDevice();
    return UpdateRuntimeFrameTiming() + static_cast<int>(GetFrameClockSeconds());
}
