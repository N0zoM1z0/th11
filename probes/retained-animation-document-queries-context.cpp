#include "AnimationImmediateDrawViews.hpp"

int __stdcall HasRetainedAnimationTextureTable(AnimationVmView *);
int __stdcall AreRetainedAnimationDocumentsIdle(RenderBatchView *);

extern "C" int __stdcall RetainedAnimationDocumentQueriesProbe(
    AnimationVmView *vm, RenderBatchView *renderer, int query)
{
    if (query)
        return HasRetainedAnimationTextureTable(vm);
    return AreRetainedAnimationDocumentsIdle(renderer);
}
