#include "StageTweenTypes.hpp"
#include "SecondaryHud.hpp"

void __stdcall SetRetainedFogTweenDuration(StageFogTween *self, int duration)
{
    self->duration = duration;
}

void __stdcall ResetRetainedFogTweenTimer(StageFogTween *self)
{
    self->time.SetFrame(-1);
}

int __stdcall ReadRetainedFogTweenDuration(const StageFogTween *self)
{
    return self->duration;
}

void __stdcall SetRetainedStageTimer(StageTimerView *self, int frame)
{
    if (!(self->flags & 1))
    {
        self->fraction = 0.0f;
        self->current = 0;
        self->previous = -999999;
        self->scale = &g_AnimationTimeScale;
        self->flags |= 1;
    }
    self->current = frame;
    self->previous = static_cast<int>(static_cast<unsigned int>(frame) - 1);
    self->fraction = static_cast<float>(frame);
}

void __stdcall RestartRetainedScreenEffectTimer(SecondaryHudScreenEffect *self)
{
    self->unknown02c = 1;
    self->time.SetFrame(-1);
}
