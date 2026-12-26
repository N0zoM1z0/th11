// Compile-only context: one self-recursive caller with independent inputs.
#include "AnimationDocument.hpp"

AnimationDocumentView *__stdcall LoadAnimationDocumentImmediate( RenderBatchView *renderer, const char *filename, int index);

extern "C" int __stdcall LoadAnimationDocumentImmediateProbe(RenderBatchView *renderer, const char *filename, int index, int *ctxOpen, int ctxDepth)
{
    int s = 0;
    for (; ctxDepth; --ctxDepth)
    {
        s += (int)(LoadAnimationDocumentImmediate(renderer, filename, index));
    }
    if (ctxOpen)
    {
        BeginLoadAnimationDocument((RenderBatchView *)ctxOpen[0], (const char *)ctxOpen[1], *(int *)(ctxOpen + 2));
        AdvanceAnimationDocument((AnimationDocumentView *)ctxOpen[0]);
    }

    return s + 1;
}
