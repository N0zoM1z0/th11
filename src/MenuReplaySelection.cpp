#include "MenuPrimary.hpp"
#include "TitleMenuLifecycle.hpp"
#include "TitleMenuRecord.hpp"
#include "AnimationVmFactory.hpp"
#include "MainRuntime.hpp"
#include "MeshEffects.hpp"
#include "SecondaryActorRuntime.hpp"
#include "SecondaryHud.hpp"
#include <new>
#include <string.h>

extern unsigned char g_RuntimeStageSelections[];
extern int g_MenuReplaySlot;
unsigned int __cdecl LoadMenuReplaySelectionCallback();
void __stdcall StartMenuTransitionOverlay(float x, float y);
int __stdcall EnqueueMenuMusicFade(float duration);

namespace
{
struct ReplaySelectionState
{
    int unknown59d0;
    int selectedRecord;
    int selectedStage;
};

template<typename T> __forceinline T &MenuField(MenuControllerView *self, unsigned int offset)
{
    return *reinterpret_cast<T *>(reinterpret_cast<unsigned char *>(self) + offset);
}

__forceinline void Select(SecondaryDebugSelectionView *selection, int value)
{
    if (selection->count)
        selection->current = selection->count <= value ? selection->count - 1 : value;
    else
        selection->current = value;
}

__forceinline void Exclude(SecondaryDebugSelectionView *selection, int value)
{
    int *excluded = reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(selection) + 0x90);
    excluded[selection->excludedCount++] = value;
}

__forceinline bool ReplayNavigation(unsigned int button)
{
    return (g_InputState.pressed & button) || (g_InputState.repeat & button);
}
}

// 0x43DD90..0x43E2EB: six-state replay selector, including the switch table.
int __stdcall UpdateMenuPage0B(MenuControllerView *self)
{
    ConfigurationAudioMenuView &page = self->page;
    TitleMenuView &owner = *reinterpret_cast<TitleMenuView *>(self);
    ReplaySelectionState &replay = MenuField<ReplaySelectionState>(self, 0x59d0);
    if (static_cast<unsigned int>(page.state) > 5) return 1;
    switch (page.state)
    {
    case 0:
    {
        int slot = g_MenuReplaySlot;
        page.selection.count = 25;
        SelectMenuItem(&page.selection, slot % 25);
        SecondaryDebugSelectionView &group = owner.selections[2];
        owner.selections[2].count = 3;
        SelectMenuItem(&group, slot / 25);
        MenuField<int>(self, 0x2a4) = 1;
        g_MenuReplaySlot = 0;
        if (!FindAnimationVmById(g_RenderBatch, MenuAnimationId(self, 92)))
        {
            StartMenuAnimation(self, 92);
            AnimationFileView *const footer = reinterpret_cast<AnimationFileView *>(g_AsciiManager->animation);
            owner.trackedAnimationId = CreateAnimationVmId(footer, 18, 22).value;
        }
        MenuAnimationId(self, 99) = CreateAnimationVmId(page.file, 99, 22);
        SetConfigurationMenuState(&page, 1);
        memset(owner.records, 0, sizeof(owner.records));
        self->flags &= ~12u;
        replay.unknown59d0 = 0;
        StartSecondaryDebugThread(&owner.worker, LoadMenuReplaySelectionCallback, self);
        // Fall through to the opening delay.
    }
    case 1:
        if (page.time.current > 6)
        {
            SetConfigurationMenuState(&page, 2);
            return 1;
        }
        break;
    case 2:
    {
        SecondaryDebugSelectionView &row = page.selection;
        row.previous = row.current;
        SecondaryDebugSelectionView &group = owner.selections[2];
        group.previous = owner.selections[2].current;
        if (ReplayNavigation(0x10)) MoveSecondaryDebugSelection(&row, -1);
        if (ReplayNavigation(0x20)) MoveSecondaryDebugSelection(&row, 1);
        if (ReplayNavigation(0x40)) MoveSecondaryDebugSelection(&group, -1);
        if (ReplayNavigation(0x80)) MoveSecondaryDebugSelection(&group, 1);
        if (group.previous != group.current) g_SoundManagerQueue.QueueEffect(12);
        if (row.previous != row.current) g_SoundManagerQueue.QueueEffect(12);
        unsigned int pressed = g_InputState.pressed;
        if (pressed & 0x102)
        {
            SetConfigurationMenuState(&page, 5);
            g_SoundManagerQueue.QueueEffect(11);
            self->flags |= 4;
            return 1;
        }
        if ((pressed & 0x80001) && owner.records[group.current * 25 + row.current])
        {
            SetConfigurationMenuState(&page, 4);
            replay.selectedRecord = group.current * 25 + row.current;
            PushConfigurationSelection(&row);
            g_SoundManagerQueue.QueueEffect(10);
            page.selection.count = 7;
            Select(&row, 0);
            for (int i = 0; i < 7; ++i)
            {
                if (!owner.records[replay.selectedRecord]->stages[i + 1].stageHeader)
                    Exclude(&row, i);
            }
            MoveSecondaryDebugSelection(&row, -1);
            MoveSecondaryDebugSelection(&row, 1);
            return 1;
        }
        break;
    }
    case 4:
    {
        if (page.time.current < 15) break;
        SecondaryDebugSelectionView &row = page.selection;
        row.previous = row.current;
        if (ReplayNavigation(0x10)) MoveSecondaryDebugSelection(&row, -1);
        if (ReplayNavigation(0x20)) MoveSecondaryDebugSelection(&row, 1);
        if (row.previous != row.current) g_SoundManagerQueue.QueueEffect(12);
        unsigned int pressed = g_InputState.pressed;
        if (pressed & 0x102)
        {
            PopConfigurationSelection(&row);
            page.selection.count = 25;
            page.selection.excludedCount = 0;
            SetConfigurationMenuState(&page, 2);
            g_SoundManagerQueue.QueueEffect(11);
            return 1;
        }
        if (pressed & 0x80001)
        {
            replay.selectedStage = row.current;
            SetConfigurationMenuState(&page, 3);
            self->flags |= 4;
            return 1;
        }
        break;
    }
    case 3:
        if (page.time.current == 2)
        {
            CreateSecondaryHudScreenEffect(5, 32, 0, 0, 57);
            StartMenuTransitionOverlay(480.0f, 392.0f);
        }
        if (page.time.current >= 32 && (self->flags & 8))
        {
            SetConfigurationMenuPage(&page, 2);
            int variant = replay.selectedStage + 1;
            g_SecondaryGameplaySelectionEC8 = reinterpret_cast<SecondaryGameplaySelectionView *>(
                g_RuntimeStageSelections + variant * 0x40);
            g_StageVariant = variant;
            g_MenuPreviousVariant = variant;
            EnqueueMenuMusicFade(6.0f);
            *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0x558) = 13;
            const char *name = reinterpret_cast<const char *>(owner.records[replay.selectedRecord]) + 0x1dc;
            char *dest = g_MenuReplayPath;
            char c;
            do
            {
                c = *name++;
                *dest++ = c;
            } while (c);
            const MenuReplayHeaderView *header = reinterpret_cast<const MenuReplayHeaderView *>(
                owner.records[replay.selectedRecord]->buffer018);
            g_MeshEffectSelection0 = header->selection0;
            g_MeshEffectSelection1 = static_cast<const volatile int &>(header->selection1);
            int difficulty = header->difficulty;
            g_MenuEntryMode = 2;
            g_SecondaryActorDifficulty = difficulty;
            g_MenuReplaySlot = replay.selectedRecord;
            return 1;
        }
        break;
    case 5:
        if (page.time.current >= 6 && (self->flags & 8))
        {
            for (int i = 0; i < 100; ++i)
            {
                TitleMenuRecordView *record = owner.records[i];
                if (record)
                {
                    record->~TitleMenuRecordView();
                    ::operator delete(record);
                }
            }
            memset(owner.records, 0, sizeof(owner.records));
            StopMenuAnimation(self, 99);
            StopMenuAnimation(self, 92);
            SignalSecondaryAnimation(&owner.trackedAnimationId);
            SetConfigurationMenuPage(&page, 1);
            PopConfigurationSelection(&page.selection);
        }
        break;
    }
    return 1;
}
