#include "SecondaryGameplay.hpp"

void __stdcall StartRetainedSuspendedThread(RuntimeThreadView *,
    SecondaryDebugThreadCallback, void *);

extern "C" void __stdcall RetainedSuspendedThreadStartProbe(
    RuntimeThreadView *first, RuntimeThreadView *second,
    SecondaryDebugThreadCallback callback, void *context)
{
    StartRetainedSuspendedThread(first, callback, context);
    StartRetainedSuspendedThread(second, callback, context);
}
