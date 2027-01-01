#include "SecondaryActorState.hpp"
#include "StageTween.hpp"
#include <string.h>

namespace
{
__forceinline SecondaryVector2 ScaleControlPair(float scale, const SecondaryVector2 &value)
{
    SecondaryVector2 result = { scale * value.x, scale * value.y };
    return result;
}

__forceinline void SetPairTimer(StageTimerView *self, int frame)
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

__forceinline SecondaryVector2 AddPair(const SecondaryVector2 &left, const SecondaryVector2 &right)
{
    SecondaryVector2 result = { left.x + right.x, left.y + right.y };
    return result;
}
__forceinline SecondaryVector2 SubtractPair(const SecondaryVector2 &left, const SecondaryVector2 &right)
{
    SecondaryVector2 result = { left.x - right.x, left.y - right.y };
    return result;
}
__forceinline SecondaryVector2 ScalePair(const SecondaryVector2 &value, float scale)
{
    SecondaryVector2 result = { value.x * scale, value.y * scale };
    return result;
}
}

float __stdcall SecondaryPairTweenFactor(SecondaryPairTween *self)
{
    float progress = self->time.fraction / self->duration;
    unsigned int curve = static_cast<unsigned int>(self->mode) - 1;
    return curve <= 15 ? EvaluateStageEasing(curve, progress) : progress;
}

// The caller supplies a separate result slot, as for the animation pair tween.
SecondaryVector2 *__stdcall StepSecondaryPairTween(SecondaryVector2 *__restrict result, SecondaryPairTween *self)
{
    if (self->duration > 0)
    {
        AdvanceStageTimer(&self->time);
        if (self->time.current >= self->duration)
        {
            SetPairTimer(&self->time, self->duration);
            self->duration = 0;
            if (self->mode != 7)
            {
                *result = self->target;
                return result;
            }
            *result = self->initial;
            return result;
        }
    }
    if (self->mode == 7)
    {
        SecondaryVector2 previous = self->initial;
        self->initial = AddPair(previous, self->target);
        *result = self->initial;
        return result;
    }
    if (self->mode == 17)
    {
        SecondaryVector2 previous = self->initial;
        self->initial = AddPair(previous, self->control2);
        self->control2 = AddPair(self->control2, self->target);
        *result = self->initial;
        return result;
    }
    if (self->mode == 8)
    {
        float progress = self->time.fraction / self->duration;
        float a = static_cast<float>((2.0 * progress + 1.0) * ((progress - 1.0) * (progress - 1.0)));
        float b = static_cast<float>((3.0 - 2.0 * progress) * (progress * progress));
        float c = static_cast<float>((1.0 - progress) * (1.0 - progress) * progress);
        float d = static_cast<float>((progress - 1.0) * progress * progress);
        const SecondaryVector2 sum = AddPair(AddPair(AddPair(ScalePair(self->initial, a),
            ScalePair(self->target, b)), ScalePair(self->control1, c)), ScaleControlPair(d, self->control2));
        memcpy(&result->x, &sum.x, sizeof(float));
        memcpy(&result->y, &sum.y, sizeof(float));
        return result;
    }
    float factor = SecondaryPairTweenFactor(self);
    *result = AddPair(ScalePair(SubtractPair(self->target, self->initial), factor), self->initial);
    return result;
}
