#include "StageMesh.hpp"

AnimationVmView *__stdcall FindRetainedAnimationChild(unsigned int *, int);

extern "C" AnimationVmView *__stdcall RetainedAnimationChildLookupProbe(
    unsigned int *parent, int script, RenderBatchView *renderer, AnimationVmId id)
{
    FindAnimationVmById(renderer, id);
    return FindRetainedAnimationChild(parent, script);
}
