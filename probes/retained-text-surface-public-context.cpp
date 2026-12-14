#include "TextSurface.hpp"
#include "AnimationTexture.hpp"
#include "MainRuntime.hpp"
#include <string.h>

int __fastcall RetainedTextSurfaceHasBitmap(const TextSurfaceView *surface);
void __cdecl ClearRetainedTextSurfacePixels();
bool __cdecl CreateRetainedDefaultTextSurface();
void __cdecl ReleaseRetainedTextResources();

extern "C" unsigned int __stdcall RetainedTextSurfacePublicProbe(const TextSurfaceView *surface, int operation)
{
    switch (operation)
    {
    case 0: return RetainedTextSurfaceHasBitmap(surface);
    case 1: ClearRetainedTextSurfacePixels(); break;
    case 2: return CreateRetainedDefaultTextSurface();
    case 3: ReleaseRetainedTextResources(); break;
    }
    return 0;
}
