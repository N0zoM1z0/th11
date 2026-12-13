#include "AnimationDocument.hpp"

extern const char g_AnimationImmediateLoadTraceFormat[];

// 454140: the separate synchronous loader advances the actual document
// rather than waiting for the renderer's document-update pass.
AnimationDocumentView *__stdcall LoadAnimationDocumentImmediate(
    RenderBatchView *renderer, const char *filename, int index)
{
    TraceAnimationLoad(g_AnimationImmediateLoadTraceFormat, filename);
    AnimationDocumentView *file = BeginLoadAnimationDocument(renderer, filename, index);
    if (file)
    {
        file->busy = 1;
        while (file->busy)
            file = AdvanceAnimationDocument(file);
    }
    return file;
}
