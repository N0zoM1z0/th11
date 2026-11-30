#include "Front.hpp"
#include "ChainRegistration.hpp"
#include "AnimationVmFactory.hpp"

// Diagnostic link context with generic callers for the shared private ABIs.
extern "C" int __stdcall FrontRuntimeProbe(FrontInf *self, ChainElement *element,
    int priority, RuntimeThreadView *thread, AnimationFileView *file, int script, int layer)
{
    int result = InitializeFront(self);
    result += FrontUpdateCallback(self) + FrontDrawCallback(self);
    result += AddToUpdateChain(element, priority) + AddToDrawChain(element, priority);
    StopRuntimeThread(thread);
    return result + CreateAnimationVmId(file, script, layer).value;
}
