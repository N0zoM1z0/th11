// Non-runnable context; preserve independent registration elements/priorities.
#include "RuntimeSessionInitialization.hpp"
#include "ChainRegistration.hpp"

extern "C" int __stdcall RuntimeSessionInitializeProbe(int kind,
    ChainElement *element, int priority)
{
    if (kind == 0) return InitializeRuntimeSession();
    if (kind == 1) return AddToUpdateChain(element, priority);
    return AddToDrawChain(element, priority);
}
