#include "StageTweenTypes.hpp"
#include "SecondaryHud.hpp"

void __stdcall SetRetainedFogTweenDuration(int, StageFogTween *);
void __stdcall ResetRetainedFogTweenTimer(StageFogTween *);
int __stdcall ReadRetainedFogTweenDuration(const StageFogTween *);
void __stdcall SetRetainedStageTimer(StageTimerView *, int);
void __stdcall RestartRetainedScreenEffectTimer(SecondaryHudScreenEffect *);

extern "C" int __stdcall RetainedStageTimerEntriesProbe(StageFogTween *fog, const StageFogTween *other,
    StageTimerView *timer, SecondaryHudScreenEffect *effect, int duration, int frame)
{
    SetRetainedFogTweenDuration(duration, fog);
    ResetRetainedFogTweenTimer(fog);
    SetRetainedStageTimer(timer, frame);
    RestartRetainedScreenEffectTimer(effect);
    return ReadRetainedFogTweenDuration(other);
}
