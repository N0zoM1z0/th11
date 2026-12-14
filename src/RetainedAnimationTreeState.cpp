#include "StageMesh.hpp"
#include "VmBindings.hpp"

void __stdcall SuspendRetainedAnimationTree(const AnimationVmId &id)
{
    AnimationVmView *vm = FindAnimationVmById(g_RenderBatch, id);
    if (vm)
    {
        vm->flags.value = (vm->flags.value & ~2u) | 0x20000u;
        BoundVmView *bound = reinterpret_cast<BoundVmView *>(vm);
        if (!bound->marker018)
        {
            for (BoundVmNodeView *node = bound->related; node; node = node->next)
            {
                node->vm->flags &= ~2u;
                node->vm->flags |= 0x20000u;
            }
        }
    }
}

void __stdcall ResumeRetainedAnimationTree(const AnimationVmId &id)
{
    AnimationVmView *vm = FindAnimationVmById(g_RenderBatch, id);
    if (vm)
    {
        vm->flags.value = (vm->flags.value & ~0x20000u) | 2u;
        BoundVmView *bound = reinterpret_cast<BoundVmView *>(vm);
        if (!bound->marker018)
        {
            for (BoundVmNodeView *node = bound->related; node; node = node->next)
            {
                node->vm->flags |= 2u;
                node->vm->flags &= ~0x20000u;
            }
        }
    }
}
