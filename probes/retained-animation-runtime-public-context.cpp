#include "AnimationRendererLifecycle.hpp"
#include "AnimationVmId.hpp"
#include "Chain.hpp"

// Physical time-scale pair: the scale word is followed by its reference count.
struct RetainedAnimationScaleView
{
    float factor;
    int references;
};

unsigned int __fastcall IncrementRetainedVmIdCounter(AnimationVmId *counter);
void __fastcall ResetRetainedTimerScale(StageTimerView *timer);
float *__cdecl InitializeRetainedDefaultAnimationScale();

extern "C" unsigned int __stdcall RetainedAnimationRuntimePublicProbe(AnimationVmId *counter, StageTimerView *timer, int operation)
{
    switch (operation)
    {
    case 0: return IncrementRetainedVmIdCounter(counter);
    case 1: ResetRetainedTimerScale(timer); break;
    case 2: return reinterpret_cast<unsigned int>(InitializeRetainedDefaultAnimationScale());
    }
    return 0;
}
