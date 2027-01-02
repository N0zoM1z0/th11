#include "SecondaryProjectileClearEvent.hpp"
extern "C" __declspec(nothrow) void __cdecl free(void *);
#include "EndingSequence.hpp"
#include "MainRuntime.hpp"
#include "AnimationVmFactory.hpp"
#include "AsciiLifecycle.hpp"
#include "FormattedTextureText.hpp"
#include "InputBackend.hpp"
#include "MeshEffects.hpp"
#include "MusicWaveRequest.hpp"
#include "SecondaryActorRuntime.hpp"
#include "SecondaryDamage.hpp"
#include "SecondaryDialogue.hpp"
#include "SecondaryGameplay.hpp"
#include "SecondaryHud.hpp"
#include "StageScript.hpp"
#include "ResourceFile.hpp"
#include <stdlib.h>
#include <string.h>

extern char g_SecondaryProgramFilename[];
extern int g_TitleMenuInitializationState;
extern const char g_EndingBlankText[], g_EndingTrack18Filename[];
void __stdcall StartMenuTransitionOverlay(float x, float y);
int __stdcall EnqueueMenuMusicFade(float duration);
void __stdcall FreeAnimationDocumentSlot(RenderBatchView *renderer, unsigned int index);
int __stdcall OffsetSecondaryTimer(StageTimerView *self, float amount);

namespace
{
struct EndingRuntimeSceneView
{
    unsigned char unknown000[0x558];
    int next;
};

// The three-word payload view covers the fixed arguments used here.
// Cursor advancement always follows the encoded byte length.
struct EndingMessageRecord
{
    unsigned short frame;
    unsigned char opcode, payloadSize;
    int arguments[3];
};

inline AnimationVmView *RequiredLine(AnimationVmId &id)
{
    AnimationVmView *vm = FindAnimationVmById(g_RenderBatch, static_cast<const AnimationVmId &>(id));
    if (!vm) id.value = 0;
    return vm;
}

inline void AdvanceScriptTimer(StageTimerView &time)
{
    int frame = time.current;
    time.previous = frame;
    if (*time.scale > static_cast<double>(0.99f) && *time.scale < 1.01f)
    {
        ++frame;
        time.fraction = static_cast<float>(time.fraction + 1.0);
        time.current = frame;
    }
    else
    {
        time.fraction = static_cast<const volatile float &>(*time.scale) + time.fraction;
        time.current = static_cast<int>(time.fraction);
    }
}
}

// Native 0x40F4A0..0x40FB0F: 1,576 code bytes and the complete owned
// eighteen-entry switch table. A message record has a four-byte header:
// uint16 frame, uint8 opcode, uint8 payload length.
int __stdcall ProcessEndingTextInstructions(EndingTextPlayerView *self)
{
    const EndingMessageRecord *&instruction =
        *reinterpret_cast<const EndingMessageRecord **>(&self->script);
    AnimationVmId *ids = reinterpret_cast<AnimationVmId *>(self->animationIdStorage);
    if (self->flags & 4) return 0;
    if (!(g_EndingSequence->stateFlags & 1) && !(self->flags & 2) &&
        (g_InputState.current & 0x200) && (self->flags & 1))
        SetStageTimer(&self->timers[1], instruction->frame);

    if (self->timers[1].current >=
        *reinterpret_cast<const unsigned short *>(self->script))
    {
        do
        {
            switch (instruction->opcode)
            {
            case 0:
                return -1;
            case 3:
                if (!self->nextLine)
                {
                    for (int index = 0; index < 5; ++index)
                    {
                        AnimationVmView *vm = RequiredLine(self->lineIds[index]);
                        FormatTextureText(reinterpret_cast<FormattedTextVmView *>(vm),
                            0xffffff, 0, 0, 0, 0, g_EndingBlankText);
                        ClearSecondaryProjectileHitEvent(&self->lineIds[index].value);
                    }
                    AnimationVmView *vm = RequiredLine(self->lineIds[0]);
                    const char *text = DecodeSecondaryDialogueText(reinterpret_cast<const unsigned char *>(instruction) + 4);
                    FormatTextureText(reinterpret_cast<FormattedTextVmView *>(vm),
                        self->color, 0, 0, 0, 0, text);
                    SignalSecondaryProjectileHit(&self->lineIds[0].value);
                    ++self->nextLine;
                }
                else
                {
                    FormatTextureText(reinterpret_cast<FormattedTextVmView *>(
                        ClearMissingAnimationId(&self->lineIds[self->nextLine].value)),
                        self->color, 0, 0, 0, 0,
                        DecodeSecondaryDialogueText(reinterpret_cast<const unsigned char *>(instruction) + 4));
                    SignalSecondaryProjectileHit(&self->lineIds[self->nextLine].value);
                    ++self->nextLine;
                    if (self->nextLine >= 5) self->nextLine = 0;
                }
                break;
            case 4:
                for (int index = 0; index < 5; ++index)
                    ClearSecondaryProjectileHitEvent(&self->lineIds[index].value);
                break;
            case 5:
                if (self->timers[2].current <= 0)
                    SetStageTimer(&self->timers[2], instruction->arguments[0]);
                OffsetSecondaryTimer(&self->timers[2], -1.0f);
                if (instruction->arguments[0] < 0) SetStageTimer(&self->timers[2], 999);
                if (!(g_InputState.pressed & 0x80001) && self->timers[2].current > 0)
                {
                    if (g_EndingSequence->stateFlags & 1) return 0;
                    if (!(g_InputState.current & 0x200)) return 0;
                    if (self->timers[2].current % 6) return 0;
                    SetStageTimer(&self->timers[2], 0);
                }
                else
                {
                    g_SoundManagerQueue.QueueEffect(0);
                    SetStageTimer(&self->timers[2], 0);
                }
                break;
            case 6:
                if (self->timers[2].current <= 0)
                    SetStageTimer(&self->timers[2], instruction->arguments[0]);
                OffsetSecondaryTimer(&self->timers[2], -1.0f);
                if (!(g_InputState.pressed & 0x80001) && self->timers[2].current > 0)
                {
                    if (g_EndingSequence->stateFlags & 1) return 0;
                    if (!(g_InputState.current & 0x200)) return 0;
                    if (self->timers[2].current % 6) return 0;
                    SetStageTimer(&self->timers[2], 0);
                    self->nextLine = 0;
                    g_TitleMenuInitializationState = 0;
                    break;
                }
                g_SoundManagerQueue.QueueEffect(0);
                SetStageTimer(&self->timers[2], 0);
                self->nextLine = 0;
                g_TitleMenuInitializationState = 0;
                break;
            case 7:
            {
                StartMenuTransitionOverlay(480.0f, 392.0f);
                int slot = instruction->arguments[0] + 28;
                if (slot >= 0) FreeAnimationDocumentSlot(g_RenderBatch, slot);
                const EndingMessageRecord *record = instruction;
                self->flags |= 4;
                self->loadingFilename = reinterpret_cast<const char *>(record) + 8;
                self->loadingSlot = record->arguments[0];
                StartSecondaryDebugThread(reinterpret_cast<RuntimeThreadView *>(&self->worker),
                    LoadEndingAnimationFile, self);
                instruction = reinterpret_cast<const EndingMessageRecord *>(
                    reinterpret_cast<const unsigned char *>(instruction) + instruction->payloadSize + 4);
                return 0;
            }
            case 8:
            {
                AnimationVmId &slot = ids[instruction->arguments[0]];
                ReleaseSecondaryAnimation(slot);
                slot.value = 0;
                ids[instruction->arguments[0]].value = CreateAnimationVmId(
                    reinterpret_cast<AnimationFileView *>(self->files[instruction->arguments[1]]),
                    instruction->arguments[2], 22).value;
                break;
            }
            case 15:
                if (g_SecondaryActorDifficulty == 1)
                {
                    AnimationVmId &slot = ids[instruction->arguments[0]];
                    ReleaseSecondaryAnimation(slot);
                    slot.value = 0;
                    ids[instruction->arguments[0]].value = CreateAnimationVmId(
                        reinterpret_cast<AnimationFileView *>(self->files[instruction->arguments[1]]),
                        instruction->arguments[2], 22).value;
                }
                break;
            case 16:
                if (g_SecondaryActorDifficulty == 2)
                {
                    AnimationVmId &slot = ids[instruction->arguments[0]];
                    ReleaseSecondaryAnimation(slot);
                    slot.value = 0;
                    ids[instruction->arguments[0]].value = CreateAnimationVmId(
                        reinterpret_cast<AnimationFileView *>(self->files[instruction->arguments[1]]),
                        instruction->arguments[2], 22).value;
                }
                break;
            case 17:
                if (g_SecondaryActorDifficulty == 3)
                {
                    AnimationVmId &slot = ids[instruction->arguments[0]];
                    ReleaseSecondaryAnimation(slot);
                    slot.value = 0;
                    ids[instruction->arguments[0]].value = CreateAnimationVmId(
                        reinterpret_cast<AnimationFileView *>(self->files[instruction->arguments[1]]),
                        instruction->arguments[2], 22).value;
                }
                break;
            case 9:
                self->color = instruction->arguments[0];
                break;
            case 10:
                QueueMusicWaveRequest(0, reinterpret_cast<const char *>(instruction) + 4);
                if (!strcmp(reinterpret_cast<const char *>(instruction) + 4,
                    g_EndingTrack18Filename))
                    StartSecondaryGameplayAudio(0, 15);
                else StartSecondaryGameplayAudio(0, 16);
                break;
            case 11:
                EnqueueMenuMusicFade(3.0f);
                self->flags &= ~1u;
                break;
            case 12:
            {
                for (int index = 0; index < 5; ++index)
                {
                    ReleaseSecondaryAnimation(self->lineIds[index]);
                    self->lineIds[index].value = 0;
                }
                unsigned char *data = ReplaceEndingMessage(
                    reinterpret_cast<const char *>(instruction) + 4);
                if (!data) return -1;
                memset(self, 0, sizeof(*self));
                instruction = reinterpret_cast<const EndingMessageRecord *>(
                    data + *reinterpret_cast<const unsigned int *>(data + 4));
                SetStageTimer(&self->timers[0], 0);
                SetStageTimer(&self->timers[1], 0);
                SetStageTimer(&self->timers[2], 0);
                self->flags |= 2;
                self->color = 0xffffff;
                continue;
            }
            case 13:
                CreateSecondaryHudScreenEffect(0, instruction->arguments[0], 0, 0, 67);
                break;
            case 14:
                CreateSecondaryHudScreenEffect(5, instruction->arguments[0], 0, 0, 67);
                break;
            }
            instruction = reinterpret_cast<const EndingMessageRecord *>(
                    reinterpret_cast<const unsigned char *>(instruction) + instruction->payloadSize + 4);
        } while (self->timers[1].current >= instruction->frame);
    }
    AdvanceScriptTimer(self->timers[1]);
    return 0;
}

unsigned char *__stdcall ReplaceEndingMessage(const char *filename)
{
    EndingSequenceView *self = g_EndingSequence;
    g_SecondaryProgramFilename[0] = 0;
    strcat(g_SecondaryProgramFilename, filename);
    unsigned char *data = LoadResourceFile(g_SecondaryProgramFilename, 0, 0);
    if (self->data)
    {
        free(self->data);
        self->data = 0;
    }
    self->data = data;
    return data;
}

void __cdecl FinishMenuTransitionOverlay()
{
    AsciiManagerObject *manager = g_AsciiManager;
    SignalSecondaryAnimation(&manager->unknown184b4);
    manager->unknown184b4 = 0;
}

inline unsigned int __stdcall LoadEndingAnimationForPlayer(EndingTextPlayerView *self)
{
    AnimationDocumentView *file = AcquireAnimationDocument(
        self->loadingSlot + 28, self->loadingFilename);
    self->files[self->loadingSlot] = file;
    self->flags &= ~4u;
    unsigned int &transition = g_AsciiManager->unknown184b4;
    SignalSecondaryAnimation(&transition);
    transition = 0;
    return 0;
}

unsigned int __cdecl LoadEndingAnimationFile()
{
    return LoadEndingAnimationForPlayer(g_EndingSequence->text);
}

inline int __stdcall UpdateEndingTextPlayer(EndingTextPlayerView *self)
{
    if (ProcessEndingTextInstructions(self)) return 1;
    AdvanceStageTimer(&self->timers[0]);
    return 0;
}

int __stdcall UpdateEndingSequence(EndingSequenceView *self)
{
    EndingTextPlayerView *text = self->text;
    if (!UpdateEndingTextPlayer(text))
    {
        ++self->frame;
        unsigned int flags = self->text->flags;
        if (!(flags & 4) && !(self->stateFlags & 2) && (flags & 2) &&
            (g_InputState.current & 0x200) && self->frame % 12)
            return 6;
        return 1;
    }
    reinterpret_cast<EndingRuntimeSceneView *>(&g_MainRuntime)->next =
        (g_MainRuntime.flags & 0x2000) ? 2 : 16;
    return 1;
}

int __fastcall EndingSequenceUpdateCallback(void *context)
{
    return UpdateEndingSequence(static_cast<EndingSequenceView *>(context));
}

int __fastcall EndingSequenceDrawCallback(void *)
{
    return 1;
}
