#include "TextSurface.hpp"

bool __stdcall SetTextSurfaceAlpha(TextSurfaceView *surface, unsigned char alpha);
extern "C" bool __stdcall TextSurfaceAlphaProbe(TextSurfaceView *surface, unsigned char alpha)
{
    return SetTextSurfaceAlpha(surface, alpha);
}
