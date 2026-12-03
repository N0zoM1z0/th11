#include "TextSurface.hpp"

TextSurfaceView *__cdecl InitializeTextSurfaceWorkspace();
bool __cdecl ReleaseTextSurfaceWorkspace();

extern "C" TextSurfaceView *__stdcall TextSurfaceLifetimeProbe(BOOL create, D3DFORMAT format)
{
    if (!create)
    {
        ReleaseTextSurfaceWorkspace();
        return 0;
    }
    TextSurfaceView *surface = InitializeTextSurfaceWorkspace();
    return CreateTextSurface(format) ? surface : 0;
}
