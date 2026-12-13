#include "AnimationDocument.hpp"

AnimationDocumentView *__stdcall LoadAnimationDocumentImmediate(
    RenderBatchView *, const char *, int);

extern "C" AnimationDocumentView *__stdcall AnimationDocumentImmediateLoadProbe(
    RenderBatchView *renderer, const char *filename, int index)
{
    return LoadAnimationDocumentImmediate(renderer, filename, index);
}
