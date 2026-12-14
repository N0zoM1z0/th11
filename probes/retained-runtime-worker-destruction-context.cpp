#include "ThreadInfLifecycle.hpp"

void __cdecl DestroyRetainedRuntimeWorker();

extern "C" void __stdcall RetainedRuntimeWorkerDestructionProbe(RuntimeThreadView *thread)
{
    DestroyRetainedRuntimeWorker();
    StopRuntimeThread(thread);
}
