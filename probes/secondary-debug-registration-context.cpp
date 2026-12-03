#include "ChainRegistration.hpp"
#include "SecondaryDebugSessionLifecycle.hpp"

// Keep the chain helpers' input priorities dynamic, as in real callers.
extern "C" int __stdcall SecondaryDebugRegistrationProbe(
    SecondaryEclDebugOwner *owner, ChainElement *element, int priority)
{
    int result = RegisterSecondaryDebugSessionChains(owner);
    if (element)
        result += AddToUpdateChain(element, priority);
    return result + AddToDrawChain(element, priority);
}
