#include "StageTweenTypes.hpp"
#include "SecondaryHud.hpp"

void __stdcall SetRetainedFogTweenDuration(StageFogTween *, int);
void __stdcall ResetRetainedFogTweenTimer(StageFogTween *);
int __stdcall ReadRetainedFogTweenDuration(const StageFogTween *);
void __stdcall SetRetainedStageTimer(StageTimerView *, int);
void __stdcall RestartRetainedScreenEffectTimer(SecondaryHudScreenEffect *);

extern "C" int __stdcall RetainedStageTimerEntriesProbe(StageFogTween *fog, const StageFogTween *other,
    StageTimerView *timer, SecondaryHudScreenEffect *effect, int duration, int frame)
{
    SetRetainedFogTweenDuration(fog, duration);
    ResetRetainedFogTweenTimer(fog);
    SetRetainedStageTimer(timer, frame);
    RestartRetainedScreenEffectTimer(effect);
    return ReadRetainedFogTweenDuration(other);
}
