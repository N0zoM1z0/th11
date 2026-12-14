#include "AnimationRendererLifecycle.hpp"
#include "AnimationVmId.hpp"
#include "Chain.hpp"

// Physical time-scale pair: the scale word is followed by its reference count.
struct RetainedAnimationScaleView
{
    float factor;
    int references;
};

void __stdcall LinkRetainedChainNodes(ChainNode *previous, ChainNode *next);
int __stdcall RetainedVmIdsEqual(const AnimationVmId *left, const AnimationVmId *right);
int __stdcall RetainedRendererContainsVm(const AnimationRenderer *renderer, const StageEmbeddedVm *vm);
void __stdcall ReleaseRetainedAnimationScaleReference(RetainedAnimationScaleView *scale);
float __stdcall ReadRetainedStageTimerFraction(const StageTimerView *timer);
float __stdcall ReadRetainedStageTimerFractionCopy(const StageTimerView *timer);
float __stdcall ApplyRetainedAnimationScale(const RetainedAnimationScaleView *scale, float value);
extern "C" unsigned int __stdcall RetainedAnimationRuntimePublicProbe(AnimationVmId *, StageTimerView *, int);

extern "C" float __stdcall RetainedAnimationRuntimeFloatProbe(const StageTimerView *timer, const RetainedAnimationScaleView *scale, float value, int operation)
{
    switch (operation)
    {
    case 0: return ReadRetainedStageTimerFraction(timer);
    case 1: return ReadRetainedStageTimerFractionCopy(timer);
    case 2: return ApplyRetainedAnimationScale(scale, value);
    }
    return 0.0f;
}

extern "C" unsigned int __stdcall RetainedAnimationRuntimeProbe(StageTimerView *timer, RetainedAnimationScaleView *scale, AnimationVmId *counter, const AnimationVmId *left, const AnimationVmId *right, const AnimationRenderer *renderer, const StageEmbeddedVm *vm, ChainNode *previous, ChainNode *next, float value, int operation)
{
    switch (operation)
    {
    case 3: LinkRetainedChainNodes(previous, next); break;
    case 4: return RetainedVmIdsEqual(left, right);
    case 5: return RetainedRendererContainsVm(renderer, vm);
    case 6: ReleaseRetainedAnimationScaleReference(scale); break;
    case 20: return static_cast<unsigned int>(RetainedAnimationRuntimeFloatProbe(timer, scale, value, operation - 20));
    case 21: return static_cast<unsigned int>(RetainedAnimationRuntimeFloatProbe(timer, scale, value, operation - 20));
    case 22: return static_cast<unsigned int>(RetainedAnimationRuntimeFloatProbe(timer, scale, value, operation - 20));
    default: return RetainedAnimationRuntimePublicProbe(counter, timer, operation);
    }
    return 0;
}
