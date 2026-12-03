#include "MainWindow.hpp"

BOOL __stdcall ReadRuntimeWindowed(const WindowRuntimeView *self);
void __cdecl ResetRuntimeSceneSelection();

extern "C" BOOL __stdcall RuntimeStartupStateHelpersProbe(const WindowRuntimeView *self, bool reset)
{
    if (reset)
        ResetRuntimeSceneSelection();
    return ReadRuntimeWindowed(self);
}
