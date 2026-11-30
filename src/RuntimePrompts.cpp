#include "RuntimePrompts.hpp"
#include "AnimationVmFactory.hpp"

void __stdcall SignalSecondaryAnimationEvent(AnimationVmId id, short event);
void __stdcall PositionSecondaryAnimationRaw(AnimationVmId id, const CameraVector *position);

namespace
{
struct RuntimePromptView
{
    unsigned char unknown000[0x58c];
    AnimationFileView *file;
    unsigned char unknown590[0x93c - 0x590];
    int state;
};

inline RuntimePromptView &Prompt(MainRuntimeView *self)
{
    return *reinterpret_cast<RuntimePromptView *>(self);
}


}

// 0x42A5A0 / 0x42A6A0: distinct entries with the same observed creation body.
void __stdcall BeginRuntimePrompt(MainRuntimeView *self, const CameraVector *position)
{
    if (!Prompt(self).state)
    {
        g_RuntimePromptAnimations[0] = CreateAnimationVmId(Prompt(self).file, 0, 22);
        g_RuntimePromptAnimations[1] = CreateAnimationVmId(Prompt(self).file, 1, 22);
        g_RuntimePromptAnimations[2] = CreateAnimationVmId(Prompt(self).file, 2, 22);
        Prompt(self).state = 1;
        PositionSecondaryAnimationRaw(g_RuntimePromptAnimations[0], position);
        PositionSecondaryAnimationRaw(g_RuntimePromptAnimations[1], position);
        PositionSecondaryAnimationRaw(g_RuntimePromptAnimations[2], position);
    }
}

void __stdcall BeginRuntimePromptAlternate(MainRuntimeView *self, const CameraVector *position)
{
    if (!Prompt(self).state)
    {
        g_RuntimePromptAnimations[0] = CreateAnimationVmId(Prompt(self).file, 0, 22);
        g_RuntimePromptAnimations[1] = CreateAnimationVmId(Prompt(self).file, 1, 22);
        g_RuntimePromptAnimations[2] = CreateAnimationVmId(Prompt(self).file, 2, 22);
        Prompt(self).state = 1;
        PositionSecondaryAnimationRaw(g_RuntimePromptAnimations[0], position);
        PositionSecondaryAnimationRaw(g_RuntimePromptAnimations[1], position);
        PositionSecondaryAnimationRaw(g_RuntimePromptAnimations[2], position);
    }
}

// 0x42A640: event 1 dismisses the three IDs and returns to state zero.
void __stdcall DismissRuntimePrompt(MainRuntimeView *self)
{
    if (Prompt(self).state == 1)
    {
        SignalSecondaryAnimationEvent(g_RuntimePromptAnimations[0], 1);
        SignalSecondaryAnimationEvent(g_RuntimePromptAnimations[1], 1);
        SignalSecondaryAnimationEvent(g_RuntimePromptAnimations[2], 1);
        g_RuntimePromptAnimations[0] = AnimationVmId(0);
        g_RuntimePromptAnimations[1] = AnimationVmId(0);
        g_RuntimePromptAnimations[2] = AnimationVmId(0);
        Prompt(self).state = 0;
    }
    if (g_RuntimePromptFlag) g_RuntimePromptFlag = 0;
}

// 0x42A740: event 2 clears the IDs and advances the runtime state to two.
void __stdcall CompleteRuntimePrompt(MainRuntimeView *self)
{
    if (Prompt(self).state == 1)
    {
        SignalSecondaryAnimationEvent(g_RuntimePromptAnimations[0], 2);
        SignalSecondaryAnimationEvent(g_RuntimePromptAnimations[1], 2);
        SignalSecondaryAnimationEvent(g_RuntimePromptAnimations[2], 2);
        g_RuntimePromptAnimations[0] = AnimationVmId(0);
        g_RuntimePromptAnimations[1] = AnimationVmId(0);
        g_RuntimePromptAnimations[2] = AnimationVmId(0);
        Prompt(self).state = 2;
    }
    if (g_RuntimePromptFlag) g_RuntimePromptFlag = 0;
}
