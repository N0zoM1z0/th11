// Non-runnable context: retain both observed standard stack-call boundaries.
#include "RuntimeFrameModes.hpp"
#include "Chain.hpp"
extern "C" int __stdcall RuntimeFrameModesProbe(RuntimeFrameScheduleView *a, RuntimeFrameScheduleView *b, ChainManagerView *manager,
    void (__cdecl *observe)(int (__stdcall *)(RuntimeFrameScheduleView *)))
{
    observe(RunAdaptiveFrame);
    observe(RunFixedRateFrame);
    int result = manager->ExecuteUpdateChain();
    result += RunAdaptiveFrame(a);
    result += RunFixedRateFrame(b);
    return result;
}
