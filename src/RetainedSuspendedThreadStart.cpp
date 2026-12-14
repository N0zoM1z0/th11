#include "SecondaryGameplay.hpp"
#include "FrameLoop.hpp"
#include <process.h>

// The neighboring ordinary starter uses zero creation flags.
void __stdcall StartRetainedSuspendedThread(RuntimeThreadView *thread,
    SecondaryDebugThreadCallback callback, void *context)
{
    StopRuntimeThread(thread);
    thread->unknown18 = reinterpret_cast<unsigned int>(callback);
    thread->pending = 1;
    thread->stopRequested = 0;
    thread->thread = reinterpret_cast<HANDLE>(_beginthreadex(
        0, 0, reinterpret_cast<unsigned (__stdcall *)(void *)>(callback),
        context, CREATE_SUSPENDED, &thread->unknown08));
}
