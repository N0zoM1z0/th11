#include "StageTweenTypes.hpp"
#include "SecondaryActorState.hpp"
#include "SecondaryPlayerController.hpp"

// Independent retained operations on the reviewed physical tween and script layouts.

int __stdcall ReadRetainedStageVectorDuration(const StageVectorTween *tween)
{
    return tween->duration;
}

void __stdcall SetRetainedFogTweenMode(StageFogTween *tween, int mode)
{
    tween->mode = mode;
}

void __stdcall CopyRetainedStageFog(StageFogView *output, const StageFogView *source)
{
    *output = *source;
}

void __stdcall SetRetainedFogTweenTarget(const StageFogView *source, StageFogTween *tween)
{
    tween->target = *source;
}

void __stdcall StopRetainedFogTween(StageFogTween *tween)
{
    tween->duration = 0;
}

void __stdcall SetRetainedStageVectorMode(StageVectorTween *tween, int mode)
{
    tween->mode = mode;
}

void __stdcall SetRetainedStageVectorDuration(int duration, StageVectorTween *tween)
{
    tween->duration = duration;
}

int __stdcall ReadRetainedStageVectorMode(const StageVectorTween *tween)
{
    return tween->mode;
}

void __stdcall SubtractRetainedScriptTime(SecondaryManager *manager, float value)
{
    manager->current->time -= value;
}

void __cdecl ClampRetainedControllerGauge()
{
    if (g_SecondaryControllerGauge < -1024) g_SecondaryControllerGauge = -1024;
}
