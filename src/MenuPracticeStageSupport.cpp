#include "MenuPracticeStage.hpp"
#include "DirectPositionAnimationFileView.hpp"
#include "AsciiLifecycle.hpp"
#include "SoundQueue.hpp"

void __stdcall StartMenuTransitionOverlay(float x, float y)
{
    CameraVector position = {x, y, 0.0f};
    AsciiManagerObject *self = g_AsciiManager;
    if (!self->unknown184b4)
        self->unknown184b4 = reinterpret_cast<DirectPositionAnimationFileView *>(self->animation)
            ->CreateDirectPositionAnimationVmId(&position, 0x10, 0x16).value;
}

int __stdcall EnqueueMenuMusicFade(float duration)
{
    float adjusted;
    if (g_AnimationTimeScale == 0.0f)
        adjusted = duration;
    else if (g_AnimationTimeScale > 1.0f)
        adjusted = duration;
    else
        adjusted = duration / g_AnimationTimeScale;
    duration = adjusted;
    int value = static_cast<int>(duration);
    EnqueueSoundCommand(&g_SoundManagerQueue, 5, value, "");
    return 0;
}
