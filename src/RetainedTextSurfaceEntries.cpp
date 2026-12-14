#include "TextSurface.hpp"
#include "AnimationTexture.hpp"
#include "MainRuntime.hpp"
#include <string.h>

// Independent retained operations on the existing physical text workspace.

void * __stdcall ReadRetainedTextSurfacePixels(const TextSurfaceView *surface)
{
    return surface->pixels;
}

D3DFORMAT __stdcall ReadRetainedTextSurfaceFormat(const TextSurfaceView *surface)
{
    return surface->format;
}

HDC __stdcall ReadRetainedTextSurfaceDc(const TextSurfaceView *surface)
{
    return surface->dc;
}

int __stdcall ReadRetainedTextSurfacePitch(const TextSurfaceView *surface)
{
    return surface->pitch;
}

int __stdcall ReadRetainedTextSurfaceWidth(const TextSurfaceView *surface)
{
    return surface->width;
}

int __stdcall ReadRetainedTextSurfaceHeight(const TextSurfaceView *surface)
{
    return surface->height;
}

int __fastcall RetainedTextSurfaceHasBitmap(const TextSurfaceView *surface)
{
    return surface->bitmap != 0;
}

void __cdecl ClearRetainedTextSurfacePixels()
{
    memset(g_TextSurface.pixels, 0, g_TextSurface.imageBytes);
}

bool __cdecl CreateRetainedDefaultTextSurface()
{
    if (CreateTextSurface(D3DFMT_A4R4G4B4)) return true;
    return CreateTextSurface(D3DFMT_A8R8G8B8);
}

IDirect3DTexture9 *__stdcall CreateRetainedTextTexture(unsigned int width, unsigned int height)
{
    IDirect3DTexture9 *texture;
    D3DXCreateTexture(static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice), width, height, 1, 0, D3DFMT_A1R5G5B5, D3DPOOL_MANAGED, &texture);
    return texture;
}

void __cdecl ReleaseRetainedTextResources()
{
    ReleaseTextSurface();
    DeleteObject(g_LargeGothicFont);
    DeleteObject(g_SmallGothicFont);
    DeleteObject(g_LargeMinchoFont);
    DeleteObject(g_SmallMinchoFont);
}
