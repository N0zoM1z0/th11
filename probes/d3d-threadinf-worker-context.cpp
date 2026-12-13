#include "D3DThreadInfLifecycle.hpp"

void __stdcall StartD3DFrameTickThread(D3DThreadInfView *self);
unsigned int __cdecl D3DFrameTickThreadEntry();

extern "C" void __stdcall D3DFrameTickThreadProbe(D3DThreadInfView *self)
{
    StartD3DFrameTickThread(self);
}
