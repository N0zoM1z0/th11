#include "MainRuntime.hpp"

void __cdecl PauseFrontAsciiChains();
void __stdcall SetFrontRuntimeMode(int mode, MainRuntimeView *self);
int __stdcall ReadFrontRuntimeOption4(MainRuntimeView *self);

extern "C" int __stdcall FrontRuntimeHelpersProbe(MainRuntimeView *self, int mode)
{
    if (mode >= 0)
    {
        PauseFrontAsciiChains();
        SetFrontRuntimeMode(mode, self);
    }
    return ReadFrontRuntimeOption4(self);
}
