#include "ScreenEffectUpdates.hpp"
#include "GameInf.hpp"
#include "StageScript.hpp"
#include "Random.hpp"
#include "MainRuntime.hpp"

extern int g_TitleMenuInitializationState;
extern RandomStateView g_TextRandomState;

namespace
{
__forceinline int &EffectOpacity(SecondaryHudScreenEffect *self)
{
    // The shared physical view stores a word here; these updates clamp it as signed.
    return *reinterpret_cast<int *>(&self->value018);
}

__forceinline void ShakeCamera(CameraView *camera, float amplitude)
{
    switch (RandomNext32(&g_TextRandomState) % 3)
    {
    case 0: camera->offsetX = 0.0f; break;
    case 1: camera->offsetX = amplitude; break;
    case 2: camera->offsetX = -amplitude; break;
    }
    switch (RandomNext32(&g_TextRandomState) % 3)
    {
    case 0: camera->offsetY = 0.0f; break;
    case 1: camera->offsetY = amplitude; break;
    case 2: camera->offsetY = -amplitude; break;
    }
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

int __fastcall ScreenEffectUpdate1(void *context)
{
    SecondaryHudScreenEffect *self = static_cast<SecondaryHudScreenEffect *>(context);
    if (g_TitleMenuInitializationState) return 7;
    AdvanceStageTimer(&self->time);
    if (self->time.current >= self->duration) return 7;
    int initial = static_cast<int>(self->color0);
    float amplitude = (static_cast<int>(self->color1) - initial) * self->time.fraction;
    amplitude /= self->duration;
    amplitude += initial;
    CameraView *camera = reinterpret_cast<CameraView *>(
        reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0x434);
    ShakeCamera(camera, amplitude);
    return 1;
}

int __fastcall ScreenEffectUpdate8(void *context)
{
    SecondaryHudScreenEffect *self = static_cast<SecondaryHudScreenEffect *>(context);
    if (g_TitleMenuInitializationState) return 7;
    if (!g_Game || (g_Game->flag0 | g_Game->flag2)) return 1;
    if (!(*reinterpret_cast<const unsigned int *>(
            reinterpret_cast<const unsigned char *>(g_Game) + 0x60) & 0x72))
    {
        AdvanceStageTimer(&self->time);
        float factor;
        int rise = static_cast<int>(self->color0);
        if (self->time.current < rise)
            factor = self->time.fraction / rise;
        else
        {
            int hold = static_cast<int>(self->color1);
            if (self->time.current < hold + rise)
                factor = 1.0f;
            else if (self->time.current < (hold + rise) + static_cast<int>(self->value028))
            {
                float remaining = static_cast<float>(static_cast<unsigned int>(hold + rise) + self->value028) - self->time.fraction;
                factor = remaining / self->value028;
            }
            else return 7;
        }
        float amplitude = self->duration * factor;
        CameraView *camera = reinterpret_cast<CameraView *>(
            reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0x204);
        ShakeCamera(camera, amplitude);
        return 1;
    }
    return 1;
}
