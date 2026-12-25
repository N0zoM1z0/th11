#include "EndingSequence.hpp"
#include "AnimationVmFactory.hpp"
#include "StageMesh.hpp"
#include "MeshEffects.hpp"
#include "FormattedTextureText.hpp"
#include "SecondaryGameplay.hpp"
#include "ResourceFile.hpp"

int __stdcall OffsetSecondaryTimer(StageTimerView *self, float amount);
void __stdcall StartMenuTransitionOverlay(float x, float y);
int __stdcall EnqueueMenuMusicFade(float duration);
void __stdcall FreeAnimationDocumentSlot(RenderBatchView *renderer, unsigned int index);

extern "C" int __stdcall EndingScriptProbe(EndingSequenceView *self,
    EndingTextPlayerView *text, RenderBatchView *renderer, StageTimerView *timer,
    float amount, int value, AnimationFileView *file, SecondaryDebugThreadCallback callback,
    const char *filename)
{
    AnimationVmView *vm = FindAnimationVmById(renderer, AnimationVmId(value));
    OffsetSecondaryTimer(timer, amount);
    g_SoundManagerQueue.QueueEffect(value);
    FormatTextureText(reinterpret_cast<FormattedTextVmView *>(vm), value, value,
        value, value, value, reinterpret_cast<const char *>(text->script));
    CreateAnimationVmId(file, value, value);
    unsigned int size;
    LoadResourceFile(filename, &size, value);
    AcquireAnimationDocument(value, filename);
    FreeAnimationDocumentSlot(renderer, value);
    EnqueueMenuMusicFade(amount);
    StartMenuTransitionOverlay(amount, amount);
    StartSecondaryDebugThread(reinterpret_cast<RuntimeThreadView *>(&text->worker),
        callback, self);
    return ProcessEndingTextInstructions(text) + UpdateEndingSequence(self);
}
