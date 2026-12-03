#include "RuntimeChainOwner.hpp"
#include "FrameLoop.hpp"
#include <new>

extern "C" int __stdcall RuntimeChainOwnerProbe(RuntimeChainOwner *owner,
    ChainManagerView *manager, RuntimeThreadView *thread, ChainElement *element)
{
    if (owner)
    {
        owner->~RuntimeChainOwner();
        ::operator delete(owner);
    }
    StopRuntimeThread(thread);
    if (element)
    {
        UnregisterChainElement(manager, element);
        DrainRuntimeChain(element, manager);
    }
    return manager->ExecuteUpdateChain();
}
