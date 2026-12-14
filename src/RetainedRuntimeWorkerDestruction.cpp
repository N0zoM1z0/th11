#include "ThreadInfLifecycle.hpp"

// The native exit helper runs the base thread destructor on the
// embedded runtime worker, without deleting the containing runtime.
void __cdecl DestroyRetainedRuntimeWorker()
{
    reinterpret_cast<ThreadInfView *>(&FrameRuntime().worker)->ThreadInfView::~ThreadInfView();
}
