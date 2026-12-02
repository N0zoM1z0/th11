#include "RuntimeFrameRate.hpp"
#include "AsciiFormatting.hpp"

extern "C" int __stdcall RuntimeFrameRateProbe(const RuntimeFrameRateView *state,
    AsciiManagerView *ascii, const float *position, const char *format, double value)
{
    AsciiManagerPrintSmall(ascii, position, format, value);
    return DrawRuntimeFrameRate(state);
}

extern "C" __declspec(dllexport) int __fastcall RuntimeFrameRateTailBoundary(
    const RuntimeFrameRateView *state)
{
    return DrawRuntimeFrameRate(state);
}
