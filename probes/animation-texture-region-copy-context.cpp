#include "RenderBatch.hpp"
#include <windows.h>

void __stdcall CopyAnimationTextureRegion(RenderBatchView *renderer,
    int destinationDocument, int destinationTexture, int sourceDocument,
    int sourceTexture, const RECT *destinationRect, const RECT *sourceRect);

extern "C" void __stdcall AnimationTextureRegionCopyProbe(RenderBatchView *renderer,
    int destinationDocument, int destinationTexture, int sourceDocument,
    int sourceTexture, const RECT *destinationRect, const RECT *sourceRect)
{
    CopyAnimationTextureRegion(renderer, destinationDocument, destinationTexture,
        sourceDocument, sourceTexture, destinationRect, sourceRect);
}
