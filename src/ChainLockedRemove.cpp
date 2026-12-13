#include "Chain.hpp"
#include "MainRuntime.hpp"

// The independent removal entry brackets the ordinary chain unlink with the
// runtime's optional critical section.
void __stdcall UnregisterChainElementLocked(ChainElement *element, ChainManagerView *manager)
{
    if (!element)
        return;
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[0]);
        ++g_MainRuntime.criticalDepth[0];
    }
    UnregisterChainElement(manager, element);
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[0]);
        --g_MainRuntime.criticalDepth[0];
    }
}
