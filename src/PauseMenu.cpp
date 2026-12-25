#include "PauseMenu.hpp"
#include "ReplayRecordFactories.hpp"
#include "MenuPrimary.hpp"
#include "MenuPartnerSelection.hpp"
#include "SecondaryPlayerController.hpp"
#include "MeshEffects.hpp"
#include "VmBindings.hpp"
#include "SecondaryReplayState.hpp"
#include "GameInf.hpp"
#include <stdio.h>
#include <string.h>
#include <time.h>

extern const char g_MenuScoreNameKeys[];

namespace
{

struct ReplaySaveMetadata
{
    unsigned char unknown000[0x68];
    int stage;
};
typedef char ReplaySaveStageOffset[(offsetof(ReplaySaveMetadata, stage) == 0x68) ? 1 : -1];

__forceinline void Choose(int value, SecondaryDebugSelectionView *selection)
{
    if (selection->count)
        selection->current = value >= selection->count ?
            static_cast<int>(static_cast<unsigned int>(selection->count) - 1) :
            value < 0 ? 0 : value;
    else selection->current = value;
}

struct SelectionExclusions
{
    unsigned char unknown000[0x90];
    int excluded[16];
    int wrapEnabled, excludedCount;
};
__forceinline void Exclude(SecondaryDebugSelectionView *selection, int value)
{
    SelectionExclusions *storage = reinterpret_cast<SelectionExclusions *>(selection);
    storage->excluded[storage->excludedCount++] = value;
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
__forceinline void SignalChoice(PauseMenuView *self, int base)
{
    SignalSecondaryAnimationEvent(self->root, static_cast<short>(self->selection.current + base));
}
__forceinline void SignalOpening(PauseMenuView *self)
{
    // The by-value copy gives the native load order before the lookup.
    AnimationVmId id = self->root;
    AnimationVmView *vm = FindAnimationVmById(g_RenderBatch, id);
    if (vm)
    {
        reinterpret_cast<SecondaryActorAnimationView *>(vm)->event = 14;
        BoundVmView *bound = reinterpret_cast<BoundVmView *>(vm);
        if (!bound->marker018)
            for (BoundVmNodeView *node = bound->related; node; node = node->next)
                reinterpret_cast<SecondaryActorAnimationView *>(node->vm)->event = 14;
    }
}
__forceinline void CancelToResume(PauseMenuView *self)
{
    Choose(0, &self->selection);
    SignalSecondaryAnimation(&self->backdrop.value);
    SignalSecondaryAnimation(&self->root.value);
    self->state = 4;
    SetStageTimer(&self->time, 0);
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
__forceinline int &RuntimeMode()
{
    return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0x558);
}
}

void __stdcall UpdatePauseMenu(PauseMenuView *self)
{
    char filename[64];
    switch (self->state)
    {
    case 1:
        if (self->time.current < 10) break;
        self->state = 3;
        self->selection.count = 4;
        if (g_Game->mode) Exclude(&self->selection, 2);
        self->selection.wrapEnabled = 1;
        Choose(0, &self->selection);
        SignalChoice(self, 7);
        self->openingKind = 0;
        break;
    case 2:
        if (self->time.current < 10) break;
        self->state = 3;
        self->selection.count = 4;
        Exclude(&self->selection, 2);
        Exclude(&self->selection, 0);
        self->selection.wrapEnabled = 1;
        Choose(1, &self->selection);
        SignalChoice(self, 7);
        self->openingKind = 1;
        break;
    case 3:
        if (Vertical(&self->selection))
        {
            SignalChoice(self, 7);
            g_SoundManagerQueue.QueueEffect(12);
        }
        if (g_InputState.pressed & 0x80001)
        {
            g_SoundManagerQueue.QueueEffect(10);
            switch (self->selection.current)
            {
            case 0:
                SignalSecondaryAnimation(&self->backdrop.value);
                SignalSecondaryAnimation(&self->root.value);
                self->state = 4;
                break;
            case 1:
                SignalPauseMenuChild(FindSecondaryDialogueChild(&self->root.value, 0x4e));
                self->state = g_Game->mode ? 4 : 5;
                break;
            case 2:
                SignalPauseMenuChild(FindSecondaryDialogueChild(&self->root.value, 0x4f));
                self->state = 7;
                break;
            case 3:
                SignalPauseMenuChild(FindSecondaryDialogueChild(&self->root.value, 0x50));
                self->state = 5;
                self->state = g_Game->mode ? 4 : 5;
                break;
            }
            SetStageTimer(&self->time, 0);
        }
        if (!self->openingKind && (g_InputState.pressed & 0x200000))
        {
            g_SoundManagerQueue.QueueEffect(10);
            SignalPauseMenuChild(FindSecondaryDialogueChild(&self->root.value, 0x50));
            self->state = 4;
            SetStageTimer(&self->time, 0);
            Choose(3, &self->selection);
            SignalSecondaryAnimation(&self->backdrop.value);
        }
        if (g_InputState.pressed & 0x10000)
        {
            g_SoundManagerQueue.QueueEffect(10);
            SignalPauseMenuChild(FindSecondaryDialogueChild(&self->root.value, 0x4e));
            self->state = 4;
            SetStageTimer(&self->time, 0);
            Choose(1, &self->selection);
        }
        if (!self->openingKind) goto checkCancel;
        break;
    case 5:
    case 7:
        if (self->time.current < 20) break;
        if (self->time.current == 20)
        {
            PushConfigurationSelection(&self->selection);
            self->selection.count = 2;
            self->selection.wrapEnabled = 1;
            Choose(1, &self->selection);
            SignalOpening(self);
        }
        if (self->time.current < 30) break;
        if (self->time.current == 30) SignalChoice(self, 15);
        if (Vertical(&self->selection))
        {
            SignalChoice(self, 15);
            g_SoundManagerQueue.QueueEffect(12);
        }
        if (g_InputState.pressed & 0x80001)
        {
            g_SoundManagerQueue.QueueEffect(10);
            switch (self->selection.current)
            {
            case 0:
                SignalPauseMenuChild(FindSecondaryDialogueChild(&self->root.value, 0x57));
                self->state = self->state == 7 ? 8 : 6;
                break;
            case 1:
                SignalPauseMenuChild(FindSecondaryDialogueChild(&self->root.value, 0x58));
                self->state = 6;
                break;
            }
            SetStageTimer(&self->time, 0);
        }
    // The first menu shares the cancel test of the confirmation prompt.
    checkCancel:
        if (g_InputState.pressed & 0x100)
        {
            Choose(0, &self->selection);
            SignalSecondaryAnimation(&self->backdrop.value);
            SignalSecondaryAnimation(&self->root.value);
            self->state = 4;
            SetStageTimer(&self->time, 0);
        }
        break;
    case 9:
        if (self->time.current < 10) break;
        if (Vertical(&self->selection)) g_SoundManagerQueue.QueueEffect(12);
        if (g_InputState.pressed & 0x80001)
        {
            self->state = 10;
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
            strcpy(self->name, reinterpret_cast<char *>(g_SecondaryGameplayStatistics) + 0x2dde0);
            self->namePosition = 0;
            if (strcmp(self->name, "        ")) MoveSecondaryDebugSelection(&self->keyboard, -1);
            int length = 8;
            while (length > 0 && self->name[length - 1] == ' ') --length;
            self->namePosition = length;
            g_SoundManagerQueue.QueueEffect(10);
            return;
        }
        if (g_InputState.pressed & 0x102)
        {
            self->state = 14;
            SetStageTimer(&self->time, 0);
            PopConfigurationSelection(&self->selection);
            self->selection.count = 4;
            self->selection.wrapEnabled = 1;
            SignalChoice(self, 7);
            for (int i = 0; i < 25; ++i)
            {
                DeletePauseMenuReplay(self->replays[i]);
                self->replays[i] = 0;
            }
            self->state = 4;
            Choose(1, &self->selection);
            SetStageTimer(&self->time, 0);
            g_SoundManagerQueue.QueueEffect(11);
        }
        break;
    case 10:
    {
        if (self->time.current < 10) break;
        SecondaryDebugSelectionView *keyboard = &self->keyboard;
        keyboard->previous = keyboard->current;
        if ((g_InputState.pressed & 0x10) || (g_InputState.repeat & 0x10))
            MoveSecondaryDebugSelection(keyboard, -13);
        if ((g_InputState.pressed & 0x20) || (g_InputState.repeat & 0x20))
            MoveSecondaryDebugSelection(keyboard, 13);
        if ((g_InputState.pressed & 0x40) || (g_InputState.repeat & 0x40))
        {
            int current = keyboard->current;
            // Use the native VC9 constant-multiply signed remainder form.
            int remainder = current - (current / 13) * 13;
            if (remainder != 0) MoveSecondaryDebugSelection(keyboard, -1);
            else MoveSecondaryDebugSelection(keyboard, 12);
        }
        if ((g_InputState.pressed & 0x80) || (g_InputState.repeat & 0x80))
        {
            int current = keyboard->current;
            // Use the native VC9 constant-multiply signed remainder form.
            int remainder = current - (current / 13) * 13;
            if (remainder != 12) MoveSecondaryDebugSelection(keyboard, 1);
            else MoveSecondaryDebugSelection(keyboard, -12);
        }
        if (keyboard->previous != keyboard->current) g_SoundManagerQueue.QueueEffect(12);
        if (g_InputState.pressed & 0x80001)
        {
            int key = keyboard->current;
            if (key < 88) TypeCharacter(self, g_MenuScoreNameKeys[key], keyboard);
            else if (key == 88) TypeCharacter(self, ' ', keyboard);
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
                WritePauseMenuReplay(filename, self->name, 1);
                int slot = self->selection.current;
                self->replays[slot] = CreateReplayPlayback(filename);
                self->state = 9;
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
                self->state = 9;
                SetStageTimer(&self->time, 0);
                return;
            }
            --self->namePosition;
            self->name[self->namePosition] = ' ';
        }
        break;
    }
    case 6:
        if (self->time.current < 20) break;
        switch (self->selection.current)
        {
        case 0:
            SignalSecondaryAnimation(&self->root.value);
            self->state = 4;
            PopConfigurationSelection(&self->selection);
            break;
        case 1:
            PopConfigurationSelection(&self->selection);
            SignalChoice(self, 7);
            self->state = 3;
            SetStageTimer(&self->time, 0);
            return;
        }
        SetStageTimer(&self->time, 0);
        break;
    case 8:
        if (self->time.current < 20) break;
        self->state = 9;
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
    case 4:
        if (self->time.current < 12) break;
        self->state = 0;
        switch (self->selection.current)
        {
        case 0: ResumePauseMenu(self); break;
        case 1:
            SignalSecondaryAnimation(&self->backdrop.value);
            SignalSecondaryAnimation(&self->root.value);
            SetSecondaryGameplayRuntimeMode(&g_MainRuntime, 4);
            break;
        case 3:
            SignalSecondaryAnimation(&self->backdrop.value);
            SignalSecondaryAnimation(&self->root.value);
            RuntimeMode() = 10 + (g_Game->mode != 0);
            break;
        }
        break;
    }
}
