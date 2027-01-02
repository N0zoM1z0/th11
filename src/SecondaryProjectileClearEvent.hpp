#pragma once
#include "SecondaryDamage.hpp"

// Retain the shared event call while making its body visible to each caller.
inline __declspec(noinline) void __stdcall ClearSecondaryProjectileHitEvent(unsigned int *id)
{
    AnimationVmView *vm = FindAnimationVmById(g_RenderBatch, AnimationVmId(*id));
    if (vm)
    {
        BoundVmView *bound = reinterpret_cast<BoundVmView *>(vm);
        reinterpret_cast<SecondaryActorAnimationView *>(vm)->event = 3;
        if (!bound->marker018)
            for (BoundVmNodeView *node = bound->related; node; node = node->next)
                reinterpret_cast<SecondaryActorAnimationView *>(node->vm)->event = 3;
    }
}
