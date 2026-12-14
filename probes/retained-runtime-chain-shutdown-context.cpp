#include "RuntimeChainOwner.hpp"
#include "FrameLoop.hpp"

void __stdcall ShutdownRetainedRuntimeChain(ChainManagerView *);

extern "C" int __stdcall RetainedRuntimeChainShutdownProbe(ChainManagerView *manager,
    RuntimeThreadView *thread, ChainElement *element)
{
    ShutdownRetainedRuntimeChain(manager);
    StopRuntimeThread(thread);
    DrainRuntimeChain(element, manager);
    return manager->ExecuteUpdateChain();
}
