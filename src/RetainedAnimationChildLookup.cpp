#include "StageMesh.hpp"

// Pointer-result counterpart of the independently retained dialogue
// child-ID query. Preserve its observed missing-parent continuation.
AnimationVmView *__stdcall FindRetainedAnimationChild(unsigned int *parent, int script)
{
    AnimationVmView *vm = FindAnimationVmById(g_RenderBatch, AnimationVmId(*parent));
    if (!vm) *parent = 0;
    for (AnimationVmNode *node = &vm->drawNode; node; node = node->next)
    {
        if (static_cast<short>(node->vm->scriptId) == script)
            return node->vm;
    }
    return 0;
}
