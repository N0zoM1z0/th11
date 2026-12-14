#include "TextSurface.hpp"
#include "AnimationTexture.hpp"
#include "MainRuntime.hpp"
#include <string.h>

void * __stdcall ReadRetainedTextSurfacePixels(const TextSurfaceView *surface);
D3DFORMAT __stdcall ReadRetainedTextSurfaceFormat(const TextSurfaceView *surface);
HDC __stdcall ReadRetainedTextSurfaceDc(const TextSurfaceView *surface);
int __stdcall ReadRetainedTextSurfacePitch(const TextSurfaceView *surface);
int __stdcall ReadRetainedTextSurfaceWidth(const TextSurfaceView *surface);
int __stdcall ReadRetainedTextSurfaceHeight(const TextSurfaceView *surface);
IDirect3DTexture9 *__stdcall CreateRetainedTextTexture(unsigned int width, unsigned int height);
extern "C" unsigned int __stdcall RetainedTextSurfacePublicProbe(const TextSurfaceView *, int);

extern "C" unsigned int __stdcall RetainedTextSurfaceProbe(const TextSurfaceView *surface, unsigned int width, unsigned int height, int operation)
{
    switch (operation)
    {
    case 4: return reinterpret_cast<unsigned int>(ReadRetainedTextSurfacePixels(surface));
    case 5: return static_cast<unsigned int>(ReadRetainedTextSurfaceFormat(surface));
    case 6: return reinterpret_cast<unsigned int>(ReadRetainedTextSurfaceDc(surface));
    case 7: return static_cast<unsigned int>(ReadRetainedTextSurfacePitch(surface));
    case 8: return static_cast<unsigned int>(ReadRetainedTextSurfaceWidth(surface));
    case 9: return static_cast<unsigned int>(ReadRetainedTextSurfaceHeight(surface));
    case 10: return reinterpret_cast<unsigned int>(CreateRetainedTextTexture(width, height));
    default: return RetainedTextSurfacePublicProbe(surface, operation);
    }
}
