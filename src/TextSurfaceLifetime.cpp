#include "TextSurface.hpp"

// 0x443520: initialize the global workspace header without disturbing its
// sampled noise, image byte count, or pitch.
TextSurfaceView *__cdecl InitializeTextSurfaceWorkspace()
{
    g_TextSurface.width = 0;
    g_TextSurface.height = 0;
    g_TextSurface.dc = 0;
    g_TextSurface.bitmap = 0;
    g_TextSurface.previousBitmap = 0;
    g_TextSurface.pixels = 0;
    g_TextSurface.format = static_cast<D3DFORMAT>(-1);
    return &g_TextSurface;
}

// 0x443550: forward to the existing GDI workspace release.
bool __cdecl ReleaseTextSurfaceWorkspace()
{
    return ReleaseTextSurface();
}
