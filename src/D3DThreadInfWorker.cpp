#include "D3DThreadInfLifecycle.hpp"
#include <process.h>

// This is the same stop-request field previously recovered at 0x4A577C.
extern unsigned int g_RuntimeThreadFlagA577C;

// The native CRT thread entry consumes no argument and returns zero.
unsigned int __cdecl D3DFrameTickThreadEntry()
{
    RunFrameTickWorker();
    g_RuntimeThreadFlagA577C = 1;
    return 0;
}

void __stdcall StartD3DFrameTickThread(D3DThreadInfView *self)
{
    self->tick.flags &= ~7u;
    self->tick.completedTicks = 0;
    StopRuntimeThread(reinterpret_cast<RuntimeThreadView *>(self));
    self->unknown18 = reinterpret_cast<unsigned int>(&D3DFrameTickThreadEntry);
    self->pending = 1;
    self->stopRequested = 0;
    self->thread = reinterpret_cast<HANDLE>(_beginthreadex(
        0, 0, reinterpret_cast<unsigned (__stdcall *)(void *)>(&D3DFrameTickThreadEntry),
        0, 0, &self->unknown08));
}
