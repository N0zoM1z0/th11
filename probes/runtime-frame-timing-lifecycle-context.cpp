#include "RuntimeFrameTimingLifecycle.hpp"
#include "ChainRegistration.hpp"
extern "C" RuntimeFrameTimingOwned *__stdcall RuntimeFrameTimingLifecycleProbe(
    RuntimeFrameTimingOwned *self, ChainElement *element, int priority)
{
    AddToUpdateChain(element, priority);
    AddToDrawChain(element, priority);
    RegisterRuntimeFrameTiming(self);
    return CreateRuntimeFrameTiming();
}
