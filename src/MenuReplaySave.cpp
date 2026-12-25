#include "MenuPrimary.hpp"
#include "TitleMenuLifecycle.hpp"
#include "TitleMenuRecord.hpp"
#include "ReplayRecordFactories.hpp"
#include "SecondaryReplayState.hpp"
#include "SecondaryActorRuntime.hpp"
#include "AnimationVmFactory.hpp"
#include "MainRuntime.hpp"
#include "MeshEffects.hpp"
#include "MusicWaveRequest.hpp"
#include <new>
#include <stdio.h>
#include <string.h>
#include <time.h>

extern const char g_MenuScoreNameKeys[];
extern unsigned char g_RuntimeStageSelections[];
void __stdcall DeletePauseMenuReplay(TitleMenuRecordView *record);
int __fastcall WritePauseMenuReplay(const char *filename, const char *name, int mode);

namespace
{
struct ReplaySaveMenuFields
{
    unsigned char unknown000[0x58d4];
    char name[9];
    unsigned char unknown58dd[3];
    int cursor;
    unsigned char unknown58e4[0x59d4 - 0x58e4];
    int selectedSlot;
};

typedef char ReplaySaveSlotOffset[(offsetof(ReplaySaveMenuFields, selectedSlot) == 0x59d4) ? 1 : -1];

#pragma pack(push, 4)
struct ReplaySaveHeader
{
    unsigned char unknown000[0xc];
    __time64_t timestamp;
    unsigned char unknown014[0x68 - 0x14];
    int stage;
};
#pragma pack(pop)

__forceinline bool SaveMenuNavigation(unsigned char button)
{
    const unsigned char &pressed = reinterpret_cast<const unsigned char &>(g_InputState.pressed);
    const unsigned char &repeat = reinterpret_cast<const unsigned char &>(g_InputState.repeat);
    return (pressed & button) || (repeat & button);
}

__forceinline int ReplaySaveKeyColumn(int index)
{
    int row = index / 13;
    return index - row * 13;
}

__forceinline void ResetReplaySaveSelection(SecondaryDebugSelectionView &selection)
{
    const int count = selection.count;
    if (count)
        selection.current = count <= 0 ? count - 1 : 0;
    else
        selection.current = 0;
}

__forceinline void ReleaseReplaySaveRecord(TitleMenuRecordView *record)
{
    if (record)
    {
        record->~TitleMenuRecordView();
        ::operator delete(record);
    }
}
}

// 0x43FFA0: numbered replay slots, name editing, save/reload, and close.
int __stdcall UpdateMenuPage0F(MenuControllerView *self)
{
    ConfigurationAudioMenuView &page = self->page;
    TitleMenuView &title = *reinterpret_cast<TitleMenuView *>(self);
    ReplaySaveMenuFields &save = *reinterpret_cast<ReplaySaveMenuFields *>(self);
    char filename[64];
    const unsigned int state = page.state;
    if (state > 4) return 1;
    switch (state)
    {
    case 0:
        page.selection.count = 25;
        page.selection.wrapEnabled = 1;
        ResetReplaySaveSelection(page.selection);
        g_SecondaryGameplaySelectionEC8 = reinterpret_cast<SecondaryGameplaySelectionView *>(
            g_RuntimeStageSelections + 8 * 0x40);
        g_StageVariant = 8;
        g_MenuPreviousVariant = 8;
        for (int number = 1; number <= 25; ++number)
        {
            sprintf(filename, "th11_%.2d.rpy", number);
            title.records[number - 1] = CreateReplayPlayback(filename);
        }
        MenuAnimationId(self, 0x67) = CreateAnimationVmId(page.file, 0x67, 22);
        SetConfigurationMenuState(&page, 1);
        // Fall through to the opening delay.
    case 1:
        if (page.time.current > 6)
            goto showSlots;
        break;
    case 2:
    {
        SecondaryDebugSelectionView &slots = page.selection;
        slots.previous = slots.current;
        if (SaveMenuNavigation(0x10)) MoveSecondaryDebugSelection(&slots, -1);
        if (SaveMenuNavigation(0x20)) MoveSecondaryDebugSelection(&slots, 1);
        if (slots.previous != slots.current) g_SoundManagerQueue.QueueEffect(12);
        const unsigned int pressed = g_InputState.pressed;
        if (pressed & 0x102)
        {
            SetConfigurationMenuState(&page, 4);
            g_SoundManagerQueue.QueueEffect(11);
        }
        else if (pressed & 0x80001)
        {
            SecondaryDebugSelectionView &keyboard = title.replaySelection;
            save.selectedSlot = slots.current;
            ResetReplaySaveSelection(keyboard);
            ReplayStateView *replay = g_SecondaryReplayCurrent;
            keyboard.count = 91;
            keyboard.wrapEnabled = 1;
            _time64(&static_cast<ReplaySaveHeader *>(replay->header)->timestamp);
            static_cast<ReplaySaveHeader *>(replay->header)->stage = 8;
            strcpy(save.name, reinterpret_cast<const char *>(g_SecondaryGameplayStatistics + 0x2dde0));
            save.cursor = 0;
            if (strcmp(save.name, "        ")) MoveSecondaryDebugSelection(&keyboard, -1);
            int length = 8;
            do
            {
                if (save.name[length - 1] != ' ') break;
            } while (--length > 0);
            save.cursor = length;
            g_SoundManagerQueue.QueueEffect(10);
            SetConfigurationMenuState(&page, 3);
        }
        break;
    }
    case 3:
    {
        SecondaryDebugSelectionView &keyboard = title.replaySelection;
        keyboard.previous = keyboard.current;
        if (SaveMenuNavigation(0x10)) MoveSecondaryDebugSelection(&keyboard, -13);
        if (SaveMenuNavigation(0x20)) MoveSecondaryDebugSelection(&keyboard, 13);
        if (SaveMenuNavigation(0x40))
        {
            if (ReplaySaveKeyColumn(keyboard.current) != 0)
                MoveSecondaryDebugSelection(&keyboard, -1);
            else
                MoveSecondaryDebugSelection(&keyboard, 12);
        }
        if (SaveMenuNavigation(0x80))
        {
            if (ReplaySaveKeyColumn(keyboard.current) != 12)
                MoveSecondaryDebugSelection(&keyboard, 1);
            else
                MoveSecondaryDebugSelection(&keyboard, -12);
        }
        if (keyboard.previous != keyboard.current) g_SoundManagerQueue.QueueEffect(12);

        if (g_InputState.pressed & 0x80001)
        {
            const int key = keyboard.current;
            if (key < 88)
            {
                if (save.cursor < 8)
                {
                    save.name[save.cursor] = g_MenuScoreNameKeys[key];
                    goto advanceCursor;
                }
                save.name[save.cursor - 1] = g_MenuScoreNameKeys[key];
            }
            else if (key == 88)
            {
                if (save.cursor < 8)
                {
                    save.name[save.cursor] = ' ';
                advanceCursor:
                    ++save.cursor;
                    if (save.cursor >= 8) SelectMenuItem(&keyboard, 90);
                }
                else save.name[save.cursor - 1] = ' ';
            }
            else if (key == 89)
            {
                if (!save.cursor) break;
                --save.cursor;
                save.name[save.cursor] = ' ';
            }
            else if (key == 90)
            {
                g_SoundManagerQueue.QueueEffect(44);
                sprintf(filename, "th11_%.2d.rpy", page.selection.current + 1);
                DeletePauseMenuReplay(title.records[page.selection.current]);
                WritePauseMenuReplay(filename, save.name, 0);
                const int slot = page.selection.current;
                title.records[slot] = CreateReplayPlayback(filename);
                strcpy(reinterpret_cast<char *>(g_SecondaryGameplayStatistics + 0x2dde0), save.name);
                SetConfigurationMenuState(&page, 2);
            }
            g_SoundManagerQueue.QueueEffect(10);
        }
        if (g_InputState.pressed & 0x102)
        {
            if (!save.cursor) goto showSlots;
            g_SoundManagerQueue.QueueEffect(11);
            --save.cursor;
            save.name[save.cursor] = ' ';
        }
        break;
    }
    case 4:
        if (page.time.current >= 6)
        {
            StopMenuAnimation(self, 0x67);
            StopMenuAnimation(self, 0x5c);
            SignalSecondaryAnimation(&title.trackedAnimationId);
            SetConfigurationMenuPage(&page, 1);
            PopConfigurationSelection(&page.selection);
            ReleaseReplaySaveRecord(reinterpret_cast<TitleMenuRecordView *>(g_SecondaryReplayCurrent));
            QueueMusicWaveRequest(0, "bgm/th11_00.wav");
            StartSecondaryGameplayAudio(0, 0);
            TitleMenuRecordView **record = title.records;
            for (int remaining = 25; remaining; --remaining, ++record)
                ReleaseReplaySaveRecord(*record);
            memset(title.records, 0, sizeof(title.records));
        }
        break;
    }
    return 1;

showSlots:
    SetConfigurationMenuState(&page, 2);
    return 1;
}
