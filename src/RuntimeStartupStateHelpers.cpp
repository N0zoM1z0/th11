#include "MainWindow.hpp"

BOOL __stdcall ReadRuntimeWindowed(const WindowRuntimeView *self)
{
    return self->windowed;
}

namespace
{
struct RuntimeSceneResetView
{
    unsigned char unknown000[0x554];
    int current;
    int next;
};
}

// 0x42B7D0: reset the same scene cells initialized at session startup.
void __cdecl ResetRuntimeSceneSelection()
{
    RuntimeSceneResetView &scene = *reinterpret_cast<RuntimeSceneResetView *>(&g_MainRuntime);
    scene.current = -2;
    scene.next = 0;
}
