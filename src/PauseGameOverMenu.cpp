#include "SecondaryProjectileClearEvent.hpp"
#include "PauseContinueMenu.hpp"
#include "ReplayRecordFactories.hpp"
#include "MenuPrimary.hpp"
#include "MenuPartnerSelection.hpp"
#include "SecondaryPlayerController.hpp"
#include "MeshEffects.hpp"
#include "VmBindings.hpp"
#include "SecondaryReplayState.hpp"
#include <stdio.h>
#include <string.h>
#include <time.h>

extern const char g_MenuScoreNameKeys[];

namespace
{
struct ReplaySaveMetadata { unsigned char unknown000[0x68]; int stage; };

__forceinline void Choose(int value, SecondaryDebugSelectionView *selection)
{
    if (selection->count)
        selection->current = value >= selection->count ?
            static_cast<int>(static_cast<unsigned int>(selection->count) - 1) :
            value < 0 ? 0 : value;
    else selection->current = value;
}
__forceinline int Vertical(SecondaryDebugSelectionView *selection)
{
    selection->previous = selection->current;
    if ((g_InputState.pressed & 0x10) || (g_InputState.repeat & 0x10))
        MoveSecondaryDebugSelection(selection, -1);
    if ((g_InputState.pressed & 0x20) || (g_InputState.repeat & 0x20))
        MoveSecondaryDebugSelection(selection, 1);
    return selection->previous != selection->current;
}
__forceinline void Keyboard(SecondaryDebugSelectionView *selection)
{
    selection->previous = selection->current;
    if ((g_InputState.pressed & 0x10) || (g_InputState.repeat & 0x10))
        MoveSecondaryDebugSelection(selection, -13);
    if ((g_InputState.pressed & 0x20) || (g_InputState.repeat & 0x20))
        MoveSecondaryDebugSelection(selection, 13);
    if ((g_InputState.pressed & 0x40) || (g_InputState.repeat & 0x40))
    {
        int current = selection->current;
        // Keep VC9's native constant-multiply quotient codegen, not IDIV.
        int remainder = current - (current / 13) * 13;
        if (remainder != 0) MoveSecondaryDebugSelection(selection, -1);
        else MoveSecondaryDebugSelection(selection, 12);
    }
    if ((g_InputState.pressed & 0x80) || (g_InputState.repeat & 0x80))
    {
        int current = selection->current;
        // Keep VC9's native constant-multiply quotient codegen, not IDIV.
        int remainder = current - (current / 13) * 13;
        if (remainder != 12) MoveSecondaryDebugSelection(selection, 1);
        else MoveSecondaryDebugSelection(selection, -12);
    }
    if (selection->previous != selection->current) g_SoundManagerQueue.QueueEffect(12);
}
__forceinline void TypeCharacter(PauseMenuView *self, const char &value, SecondaryDebugSelectionView *keyboard)
{
    if (self->namePosition < 8)
    {
        self->name[self->namePosition] = value;
        ++self->namePosition;
        if (self->namePosition >= 8) SelectMenuItem(keyboard, 90);
    }
    else self->name[self->namePosition - 1] = value;
}
// Start the replay name entry from the last saved name. It takes the plain
// pause menu, which orders this copy differently from the later ones.
__forceinline void BeginNameEntry(PauseMenuView *self)
{
    strcpy(self->name, reinterpret_cast<char *>(g_SecondaryGameplayStatistics) + 0x2dde0);
    self->namePosition = 0;
    if (strcmp(self->name, "        ")) MoveSecondaryDebugSelection(&self->keyboard, -1);
    int length = 8;
    while (length > 0 && self->name[length - 1] == ' ') --length;
    self->namePosition = length;
}
__forceinline void SignalChoice(PauseMenuView *self)
{
    SignalSecondaryAnimationEvent(self->root, static_cast<short>(self->selection.current + 7));
}
__forceinline void SignalOpening(AnimationVmId id, RenderBatchView *renderer)
{
    AnimationVmView *vm = FindAnimationVmById(renderer, id);
    if (vm)
    {
        reinterpret_cast<SecondaryActorAnimationView *>(vm)->event = 2;
        BoundVmView *bound = reinterpret_cast<BoundVmView *>(vm);
        if (!bound->marker018)
            for (BoundVmNodeView *node = bound->related; node; node = node->next)
                reinterpret_cast<SecondaryActorAnimationView *>(node->vm)->event = 2;
    }
}
__forceinline int CurrentScore()
{
    return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(&g_SecondaryHostSelectionState) + 4);
}
__forceinline int &RuntimeMode()
{
    return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0x558);
}
}

namespace
{
__forceinline void RecordPracticeBestScore()
{
    int *best = reinterpret_cast<int *>(g_SecondaryGameplayStatistics +
        (g_MeshEffectSelection0 * 3 + g_MeshEffectSelection1) * 0x68d4 + 0x5a4 +
        (g_SecondaryActorDifficulty * 6 + g_StageVariant) * 8);
    if (g_SecondaryActorScore > *best)
        *best = g_SecondaryActorScore;
}
}

void __stdcall UpdatePauseGameOverMenu(PauseContinueMenuView *owner)
{
    PauseContinueMenuView *self = owner;
    char filename[64];
    switch (self->state)
    {
    case 20:
        if (self->time.current >= 10 && (g_InputState.pressed & 0x80001))
        {
            g_SoundManagerQueue.QueueEffect(10);
            const AnimationVmId id = self->root;
            RenderBatchView *renderer = g_RenderBatch;
            self->state = 21;
            SignalOpening(id, renderer);
            SetStageTimer(&self->time, 0);
        }
        break;
    case 21:
        if (self->time.current < 10) break;
        CommitPauseMenuScore();
        // As in the continue menu, each path opens and signals its own choice menu.
        if (g_StageResourceFlags & 0x10)
        {
            RecordPracticeBestScore();
            self->root = CreateDefaultSecondaryDrawAnimationVmId(self->file, self->saveMode ? 0x67 : 0x68);
            self->state = 22;
            self->selection.count = 3;
            self->selection.wrapEnabled = 1;
            Choose(0, &self->selection);
            ClearSecondaryProjectileHitEvent(&self->root.value);
            SignalChoice(self);
        }
        else
        {
            PreparePauseContinueRecords(self);
            SetStageTimer(&self->time, 0);
            if (!self->unknown1f8)
            {
                self->state = 25;
                HideMenuAnimationTree(self->root);
                return;
            }
            self->root = CreateDefaultSecondaryDrawAnimationVmId(self->file, 0x62);
            self->state = 14;
            self->selection.count = 3;
            self->selection.wrapEnabled = 1;
            Choose(0, &self->selection);
            ClearSecondaryProjectileHitEvent(&self->root.value);
            SignalChoice(self);
        }
        break;
    case 22:
        if (Vertical(&self->selection))
        {
            SignalChoice(self);
            g_SoundManagerQueue.QueueEffect(12);
        }
        if (g_InputState.pressed & 0x80001)
        {
            const int current = self->selection.current;
            SignalPauseMenuChild(FindSecondaryDialogueChild(&self->root.value, current + 0x5e));
            g_SoundManagerQueue.QueueEffect(10);
            self->state = 26;
            SetStageTimer(&self->time, 0);
            CommitPauseMenuScore();
            switch (self->selection.current)
            {
            case 0:
            case 2:
                self->state = 26;
                SetStageTimer(&self->time, 0);
                g_SoundManagerQueue.QueueEffect(10);
                break;
            case 1:
                self->state = 23;
                SetStageTimer(&self->time, 0);
                HideMenuAnimationTree(self->root);
                PushConfigurationSelection(&self->selection);
                self->selection.count = 25;
                self->selection.wrapEnabled = 1;
                Choose(0, &self->selection);
                for (int i = 1; i <= 25; ++i)
                {
                    sprintf(filename, "th11_%.2d.rpy", i);
                    self->replays[i - 1] = CreateReplayPlayback(filename);
                }
                break;
            }
        }
        if (g_InputState.pressed & 0x102)
        {
            g_SoundManagerQueue.QueueEffect(11);
            if (self->selection.current != 0)
            {
                Choose(0, &self->selection);
                SignalChoice(self);
                return;
            }
        }
        break;
    case 23:
        if (self->time.current < 10) break;
        if (Vertical(&self->selection)) g_SoundManagerQueue.QueueEffect(12);
        if (g_InputState.pressed & 0x80001)
        {
            self->state = 24;
            SetStageTimer(&self->time, 0);
            Choose(0, &self->keyboard);
            self->keyboard.count = 91;
            self->keyboard.wrapEnabled = 1;
            if (self->saveMode && !(g_StageResourceFlags & 0x10))
            {
                ReplayStateView *replay = g_SecondaryReplayCurrent;
                ReplaySaveMetadata *&header = reinterpret_cast<ReplaySaveMetadata *&>(replay->header);
                _time64(reinterpret_cast<__time64_t *>(reinterpret_cast<unsigned char *>(header) + 0xc));
                header->stage = 8;
            }
            else
            {
                ReplayStateView *replay = g_SecondaryReplayCurrent;
                ReplaySaveMetadata *&header = reinterpret_cast<ReplaySaveMetadata *&>(replay->header);
                _time64(reinterpret_cast<__time64_t *>(reinterpret_cast<unsigned char *>(header) + 0xc));
                header->stage = g_StageVariant;
            }
            BeginNameEntry(self);
            g_SoundManagerQueue.QueueEffect(10);
            return;
        }
        if (g_InputState.pressed & 0x102)
        {
            self->state = 22;
            SetStageTimer(&self->time, 0);
            ShowPauseMenuAnimationTree(self->root);
            PopConfigurationSelection(&self->selection);
            self->selection.count = 3;
            self->selection.wrapEnabled = 1;
            SignalChoice(self);
            for (int i = 0; i < 25; ++i)
            {
                TitleMenuRecordView *replay = self->replays[i];
                if (replay)
                {
                    replay->~TitleMenuRecordView();
                    ::operator delete(replay);
                }
                self->replays[i] = 0;
            }
            self->state = 22;
            SetStageTimer(&self->time, 0);
            g_SoundManagerQueue.QueueEffect(11);
        }
        break;
    case 24:
        {
            if (self->time.current < 10) break;
            SecondaryDebugSelectionView *keyboard = &self->keyboard;
            Keyboard(keyboard);
            if (g_InputState.pressed & 0x80001)
            {
                int key = keyboard->current;
                if (key < 88)
                    TypeCharacter(self, g_MenuScoreNameKeys[key], keyboard);
                else if (key == 88)
                    TypeCharacter(self, ' ', keyboard);
                else if (key == 89)
                {
                    if (self->namePosition)
                    {
                        --self->namePosition;
                        self->name[self->namePosition] = ' ';
                        g_SoundManagerQueue.QueueEffect(11);
                    }
                    return;
                }
                else if (key == 90)
                {
                    g_SoundManagerQueue.QueueEffect(44);
                    sprintf(filename, "th11_%.2d.rpy", self->selection.current + 1);
                    DeletePauseMenuReplay(self->replays[self->selection.current]);
                    WritePauseMenuReplay(filename, self->name, 0);
                    int slot = self->selection.current;
                    self->replays[slot] = CreateReplayPlayback(filename);
                    self->state = 23;
                    SetStageTimer(&self->time, 0);
                    strcpy(reinterpret_cast<char *>(g_SecondaryGameplayStatistics) + 0x2dde0, self->name);
                    return;
                }
                g_SoundManagerQueue.QueueEffect(10);
            }
            if (g_InputState.pressed & 0x102)
            {
                g_SoundManagerQueue.QueueEffect(11);
                if (!self->namePosition)
                {
                    self->state = 23;
                    SetStageTimer(&self->time, 0);
                    return;
                }
                --self->namePosition;
                self->name[self->namePosition] = ' ';
            }
            break;
        }
    case 25:
        {
            if (self->time.current < 10) break;
            if (!self->unknown1f8) Keyboard(&self->keyboard);
            if (g_InputState.pressed & 0x80001)
            {
                if (self->unknown1f8) goto FinishRecordName;
                int key = self->keyboard.current;
                if (key < 88)
                    TypeCharacter(self, g_MenuScoreNameKeys[key], &self->keyboard);
                else if (key == 88)
                    TypeCharacter(self, ' ', &self->keyboard);
                else if (key == 89)
                {
                    if (!self->namePosition) return;
                    --self->namePosition;
                    self->name[self->namePosition] = ' ';
                }
                else if (key == 90)
                {
                    unsigned int character = static_cast<unsigned int>(g_MeshEffectSelection0) * 3u + g_MeshEffectSelection1;
                    unsigned int row = static_cast<unsigned int>(g_SecondaryActorDifficulty) * 10u + self->selection.current;
                    strcpy(reinterpret_cast<char *>(g_SecondaryGameplayStatistics) + character * 0x68d4u + row * 0x1cu + 0x1e, self->name);
                    strcpy(reinterpret_cast<char *>(g_SecondaryGameplayStatistics) + 0x2dde0, self->name);
                    goto FinishRecordName;
                }
                g_SoundManagerQueue.QueueEffect(10);
                return;
            }
            if (g_InputState.pressed & 0x102)
            {
                if (self->selection.current >= 0)
                {
                    if (self->namePosition)
                    {
                        g_SoundManagerQueue.QueueEffect(11);
                        --self->namePosition;
                        self->name[self->namePosition] = ' ';
                    }
                    break;
                }
                goto FinishRecordName;
            }
            break;
FinishRecordName:
            self->root = CreateDefaultSecondaryDrawAnimationVmId(self->file, 0x67);
            ShowPauseMenuAnimationTree(self->root);
            self->state = 22;
            // Keep the native practice and regular selection resets distinct.
            self->selection.count = 3;
            self->selection.wrapEnabled = 1;
            Choose(0, &self->selection);
            ClearSecondaryProjectileHitEvent(&self->root.value);
            SignalChoice(self);
            return;
        }
    case 26:
        if (self->time.current < 12) break;
        ClosePauseContinueMenu(self);
        self->state = 27;
        switch (self->selection.current)
        {
        case 0:
            SetSecondaryGameplayRuntimeMode(&g_MainRuntime, 4);
            break;
        case 1:
            SetSecondaryGameplayRuntimeMode(&g_MainRuntime, 4);
            break;
        case 2:
            RuntimeMode() = 10;
            return;
        }
        break;
    }
}
