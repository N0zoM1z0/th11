#include "StageMesh.hpp"

void __stdcall SuspendRetainedAnimationTree(const AnimationVmId &);
void __stdcall ResumeRetainedAnimationTree(const AnimationVmId &);

extern "C" AnimationVmView *__stdcall RetainedAnimationTreeStateProbe(
    const AnimationVmId *first, const AnimationVmId *second,
    RenderBatchView *renderer, AnimationVmId lookup)
{
    SuspendRetainedAnimationTree(*first);
    ResumeRetainedAnimationTree(*second);
    return FindAnimationVmById(renderer, lookup);
}
