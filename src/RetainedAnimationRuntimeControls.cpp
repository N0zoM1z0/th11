#include "AnimationRendererLifecycle.hpp"
#include "AnimationVmId.hpp"
#include "Chain.hpp"

// Physical time-scale pair: the scale word is followed by its reference count.
struct RetainedAnimationScaleView
{
    float factor;
    int references;
};

float __stdcall ReadRetainedStageTimerFraction(const StageTimerView *timer)
{
    return timer->fraction;
}

float __stdcall ReadRetainedStageTimerFractionCopy(const StageTimerView *timer)
{
    return timer->fraction;
}

void __stdcall LinkRetainedChainNodes(ChainNode *previous, ChainNode *next)
{
    previous->next = next;
    next->previous = previous;
}

int __stdcall RetainedVmIdsEqual(const AnimationVmId *left, const AnimationVmId *right)
{
    return left->value == right->value;
}

int __stdcall RetainedRendererContainsVm(const AnimationRenderer *renderer, const StageEmbeddedVm *vm)
{
    const unsigned int address = reinterpret_cast<unsigned int>(vm);
    if (address >= reinterpret_cast<unsigned int>(renderer->vms) &&
        address < reinterpret_cast<unsigned int>(renderer->used)) return 1;
    return 0;
}

unsigned int __fastcall IncrementRetainedVmIdCounter(AnimationVmId *counter)
{
    return counter->value++;
}

void __fastcall ResetRetainedTimerScale(StageTimerView *timer)
{
    if (timer->scale) --reinterpret_cast<RetainedAnimationScaleView *>(timer->scale)->references;
    timer->scale = &g_AnimationTimeScale;
}

float __stdcall ApplyRetainedAnimationScale(const RetainedAnimationScaleView *scale, float value)
{
    static_cast<volatile float &>(value) = value * scale->factor;
    return value;
}

void __stdcall ReleaseRetainedAnimationScaleReference(RetainedAnimationScaleView *scale)
{
    --scale->references;
}

float *__cdecl InitializeRetainedDefaultAnimationScale()
{
    g_AnimationTimeScale = 1.0f;
    reinterpret_cast<RetainedAnimationScaleView *>(&g_AnimationTimeScale)->references = 0;
    return &g_AnimationTimeScale;
}
