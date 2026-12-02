#include "RuntimeFrameRate.hpp"
#include "AsciiFormatting.hpp"
#include "AsciiLifecycle.hpp"
#include "MainRuntime.hpp"

// Read-only data at 0x498190, distinct from the spell-state 0.05 pool entry.
extern const double g_RuntimeFrameRateFormatBias;

int __stdcall DrawRuntimeFrameRate(const RuntimeFrameRateView *self)
{
    const int mode = *reinterpret_cast<const int *>(
        reinterpret_cast<const unsigned char *>(&g_MainRuntime) + 0x558);
    if (mode != 15)
    {
        float fps = self->fps;
        if (g_AsciiManager)
        {
            unsigned int color;
            if (fps < 30.0) color = 0xff5050ff;
            else if (fps < 40.0f) color = 0xffa0a0ff;
            else color = 0xffffffff;
            float position[3] = {588.0f, 470.0f, 0.0f};
            g_AsciiManager->color = color;
            AsciiManagerPrintSmall(reinterpret_cast<AsciiManagerView *>(g_AsciiManager),
                position, "%2.1ffps", fps + g_RuntimeFrameRateFormatBias);
            g_AsciiManager->color = 0xffffffff;
        }
    }
    return 1;
}
