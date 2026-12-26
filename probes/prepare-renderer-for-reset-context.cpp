// Compile-only context: one self-recursive caller with independent inputs.
#include "RendererTextures.hpp"

void __cdecl PrepareRendererForReset();

extern "C" int __stdcall PrepareRendererForResetProbe(int *ctxOpen, int ctxDepth)
{
    PrepareRendererForReset();
    int s = 0;
    if (ctxOpen)
    {

    }
    if (ctxDepth) s += PrepareRendererForResetProbe(ctxOpen, ctxDepth - 1) * 3;
    return s + 1;
}
