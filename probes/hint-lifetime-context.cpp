#include "HintLifetime.hpp"
#include "ChainRegistration.hpp"
#include <new>

extern "C" int __stdcall HintLifetimeProbe(HintInf *self, void *storage,
    ChainManagerView *manager, ChainElement *element, int priority)
{
    new (storage) HintInf;
    int result = InitializeHintManager(self);
    FreeHintLists(self);
    DestroyRuntimeHintManager(self);
    CreateHintManager();
    DeleteHintManager();
    UnregisterChainElement(manager, element);
    return result + AddToUpdateChain(element, priority) + AddToDrawChain(element, priority);
}
