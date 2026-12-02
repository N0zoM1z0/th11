// Non-runnable caller context; preserve independent frame and chain receivers.
#include "RuntimeApplication.hpp"
#include "FrameLoop.hpp"
#include "Chain.hpp"
extern "C" int __stdcall CallRuntimeApplication(HINSTANCE, HINSTANCE, LPSTR, int);
extern "C" int __stdcall RuntimeApplicationProbe(HINSTANCE instance, LPSTR commandLine,
    FrameLoopView *first, FrameLoopView *second, ChainManagerView *manager)
{
    int result = manager->ExecuteUpdateChain();
    result += RunFrame(first);
    result += RunFrame(second);
    return result + CallRuntimeApplication(instance, 0, commandLine, SW_SHOWNORMAL);
}
