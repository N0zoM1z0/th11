#include "AnimationImmediateDrawViews.hpp"

int __stdcall HasRetainedAnimationTextureTable(AnimationVmView *vm)
{
    AnimationSpriteView *sprite = reinterpret_cast<ImmediateVmView *>(vm)->sprite;
    AnimationDocumentSlotsView *slots =
        reinterpret_cast<AnimationDocumentSlotsView *>(g_RenderBatch);
    if (sprite == 0) return 0;
    if (sprite->fileIndex < 0) return 0;
    if (!slots->files[sprite->fileIndex]) return 0;
    return slots->files[sprite->fileIndex]->textures != 0;
}

int __stdcall AreRetainedAnimationDocumentsIdle(RenderBatchView *renderer)
{
    unsigned int i = 0;
    AnimationDocumentView **slot =
        reinterpret_cast<AnimationDocumentSlotsView *>(renderer)->files;
    for (; i < 32; ++i, ++slot)
    {
        AnimationDocumentView *file = *slot;
        if (file && (file->pendingDestroy || file->busy))
            return 0;
    }
    return 1;
}
