#include "ScreenEffectUpdates.hpp"
#include "GameInf.hpp"
#include "StageScript.hpp"

extern int g_TitleMenuInitializationState;

namespace
{
__forceinline int &EffectOpacity(SecondaryHudScreenEffect *self)
{
    // The shared physical view stores a word here; these updates clamp it as signed.
    return *reinterpret_cast<int *>(&self->value018);
}
}

int __fastcall ScreenEffectUpdate0(void *context)
{
    SecondaryHudScreenEffect *self = static_cast<SecondaryHudScreenEffect *>(context);
    if (g_TitleMenuInitializationState) return 7;
    if (self->duration)
    {
        EffectOpacity(self) = static_cast<int>(255.0 - self->time.fraction * 255.0 / self->duration);
        if (EffectOpacity(self) < 0) EffectOpacity(self) = 0;
    }
    if (self->time.current >= self->duration) return 7;
    AdvanceStageTimer(&self->time);
    return 1;
}

int __fastcall ScreenEffectUpdate2(void *context)
{
    SecondaryHudScreenEffect *self = static_cast<SecondaryHudScreenEffect *>(context);
    if (g_TitleMenuInitializationState) return 7;
    if (self->duration)
    {
        if (self->time.current < self->duration)
            EffectOpacity(self) = static_cast<int>(self->time.fraction * 255.0 / self->duration);
        else
            EffectOpacity(self) = 255;
        if (EffectOpacity(self) < 0) EffectOpacity(self) = 0;
    }
    if (self->time.current >= self->duration + 2) return 7;
    if (!g_Game || !(g_Game->flag0 | g_Game->flag2))
        AdvanceStageTimer(&self->time);
    return 1;
}

int __fastcall ScreenEffectUpdate4(void *context)
{
    SecondaryHudScreenEffect *self = static_cast<SecondaryHudScreenEffect *>(context);
    unsigned int alpha = self->color1 >> 24;
    if (g_TitleMenuInitializationState) return 0;
    if (self->time.current < self->duration)
    {
        EffectOpacity(self) = alpha - static_cast<unsigned int>(self->time.fraction *
            static_cast<float>(alpha) / self->duration);
        if (EffectOpacity(self) < 0) EffectOpacity(self) = 0;
    }
    else
    {
        int &remaining = *reinterpret_cast<int *>(&self->color0);
        if (--remaining <= 0)
        {
            EffectOpacity(self) = 0;
            return 0;
        }
        EffectOpacity(self) = 0;
        SetStageTimer(&self->time, 0);
    }
    AdvanceStageTimer(&self->time);
    return 1;
}

int __fastcall ScreenEffectUpdate6(void *context)
{
    SecondaryHudScreenEffect *self = static_cast<SecondaryHudScreenEffect *>(context);
    if (!self->unknown02c)
    {
        if (self->duration && self->time.current <= self->duration)
        {
            EffectOpacity(self) = static_cast<int>(self->time.fraction * 128.0 / self->duration);
            AdvanceStageTimer(&self->time);
            return 1;
        }
    }
    else if (self->time.current <= 8)
    {
        EffectOpacity(self) = 128 - static_cast<int>(self->time.fraction * 128.0 * 0.125);
    }
    else return 7;
    AdvanceStageTimer(&self->time);
    return 1;
}
