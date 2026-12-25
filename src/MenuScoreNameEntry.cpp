#include "MenuPrimary.hpp"
#include "TitleMenuLifecycle.hpp"
#include "AnimationVmFactory.hpp"
#include "MainRuntime.hpp"
#include "MeshEffects.hpp"
#include "MusicWaveRequest.hpp"
#include "StageScript.hpp"
#include <string.h>

extern unsigned char g_RuntimeStageSelections[];
int __stdcall InsertPauseContinueScore(unsigned char *records);

extern const char g_MenuScoreNameKeys[] =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+-=.,!?@:;[]()_/{}|~^#$%&*   ";

namespace
{
struct ScoreNameEntryView
{
    char name[9];
    unsigned char unknown58dd[3];
    int cursor;
    int noNewScore;
};

struct ScoreNameMenuView
{
    unsigned char fieldsBeforeName[0x58d4];
    ScoreNameEntryView entry;
};

__forceinline unsigned char *CharacterScores()
{
    return g_SecondaryGameplayStatistics +
        (g_MeshEffectSelection0 * 3 + g_MeshEffectSelection1) * 0x68d4;
}

__forceinline bool NameNavigation(unsigned int button)
{
    return (g_InputState.pressed & button) || (g_InputState.repeat & button);
}

__forceinline int NameKeyColumn(int index)
{
    int row = index / 13;
    return index - row * 13;
}

__forceinline void StartScoreNameAnimation(MenuControllerView *menu, int script)
{
    MenuAnimationId(menu, script) = CreateAnimationVmId(menu->page.file, script, 22);
}

__forceinline int InsertNameEntryScore(unsigned char *records)
{
    g_SecondaryGameplaySelectionEC8 = reinterpret_cast<SecondaryGameplaySelectionView *>(
        g_RuntimeStageSelections + 8 * 0x40);
    const int rank = InsertPauseContinueScore(records);
    g_SecondaryGameplaySelectionEC8 = reinterpret_cast<SecondaryGameplaySelectionView *>(
        g_RuntimeStageSelections);
    return rank;
}

__forceinline void EnterNameCharacter(ScoreNameEntryView &entry,
    SecondaryDebugSelectionView &keyboard, const char &value)
{
    if (entry.cursor < 8)
    {
        entry.name[entry.cursor] = value;
        ++entry.cursor;
        if (entry.cursor >= 8) SelectMenuItem(&keyboard, 0x5a);
    }
    else
        entry.name[entry.cursor - 1] = value;
}
}

// 0x43F6B0..0x43FC4F: opening, delayed input, name editing and exit.
int __stdcall UpdateMenuPage0E(MenuControllerView *self)
{
    ConfigurationAudioMenuView &page = self->page;
    ScoreNameMenuView &nameMenu = *reinterpret_cast<ScoreNameMenuView *>(self);
    TitleMenuView &title = *reinterpret_cast<TitleMenuView *>(self);
    unsigned int state = page.state;
    if (state > 3) return 1;
    switch (state)
    {
    case 0:
    {
        page.selection.count = 30;
        QueueMusicWaveRequest(0, "bgm/th10_17.wav");
        StartSecondaryGameplayAudio(0, 17);
        if (!FindAnimationVmById(g_RenderBatch, MenuAnimationId(self, 92)))
        {
            StartMenuAnimation(self, 92);
            AnimationFileView *file = reinterpret_cast<AnimationFileView *>(g_AsciiManager->animation);
            title.trackedAnimationId = CreateAnimationVmId(file, 18, 22).value;
        }
        StartScoreNameAnimation(self, 0x66);
        SetConfigurationMenuState(&page, 1);
        StartScoreNameAnimation(self, g_MeshEffectSelection0 + 0x96);
        StartScoreNameAnimation(self, g_MeshEffectSelection0 * 3 + g_MeshEffectSelection1 + 0x98);
        StartScoreNameAnimation(self, g_SecondaryActorDifficulty + 0x9e);

        g_StageVariant = 8;
        g_MenuPreviousVariant = 8;
        int rank = InsertNameEntryScore(g_SecondaryGameplayStatistics + 8 + (g_MeshEffectSelection0 * 3 + g_MeshEffectSelection1) * 0x68d4);
        g_StageVariant = 0;
        g_MenuPreviousVariant = 0;
        if (rank >= 0)
        {
            SetStageTimer(&page.time, 0);
            page.selection.wrapEnabled = 1;
            SelectMenuItem(&page.selection, rank);
            SecondaryDebugSelectionView &keyboard = title.replaySelection;
            int count = keyboard.count;
            if (count)
                keyboard.current = count <= 0 ? count - 1 : 0;
            else
                keyboard.current = 0;
            title.replaySelection.count = 91;
            title.replaySelection.wrapEnabled = 1;
            strcpy(nameMenu.entry.name, reinterpret_cast<const char *>(g_SecondaryGameplayStatistics + 0x2dde0));
            if (strcmp(nameMenu.entry.name, "        ")) MoveSecondaryDebugSelection(&keyboard, -1);
            int length = 8;
            while (length > 0 && nameMenu.entry.name[length - 1] == ' ') --length;
            nameMenu.entry.cursor = length;
            nameMenu.entry.noNewScore = 0;
        }
        else
        {
            int count = page.selection.count;
            if (count)
                page.selection.current = count <= -1 ? count - 1 : 0;
            else
                page.selection.current = -1;
            nameMenu.entry.noNewScore = 1;
        }
        // Fall through to the opening delay.
    }
    case 1:
        if (page.time.current > 6)
        {
            SetConfigurationMenuState(&page, 2);
        }
        break;
    case 2:
    {
        if (!nameMenu.entry.noNewScore)
        {
            SecondaryDebugSelectionView &keyboard = title.replaySelection;
            keyboard.previous = keyboard.current;
            if (NameNavigation(0x10)) MoveSecondaryDebugSelection(&keyboard, -13);
            if (NameNavigation(0x20)) MoveSecondaryDebugSelection(&keyboard, 13);
            if (NameNavigation(0x40))
            {
                if (NameKeyColumn(keyboard.current) != 0)
                    MoveSecondaryDebugSelection(&keyboard, -1);
                else
                    MoveSecondaryDebugSelection(&keyboard, 12);
            }
            if (NameNavigation(0x80))
            {
                if (NameKeyColumn(keyboard.current) != 12)
                    MoveSecondaryDebugSelection(&keyboard, 1);
                else
                    MoveSecondaryDebugSelection(&keyboard, -12);
            }
            if (keyboard.previous != keyboard.current) g_SoundManagerQueue.QueueEffect(12);
        }

        if (g_InputState.pressed & 0x80001)
        {
            if (!nameMenu.entry.noNewScore)
            {
                SecondaryDebugSelectionView &keyboard = title.replaySelection;
                int key = keyboard.current;
                if (key < 0x58)
                    EnterNameCharacter(nameMenu.entry, keyboard, g_MenuScoreNameKeys[key]);
                else if (key == 0x58)
                    EnterNameCharacter(nameMenu.entry, keyboard, ' ');
                else if (key == 0x59)
                {
                    if (!nameMenu.entry.cursor) return 1;
                    --nameMenu.entry.cursor;
                    nameMenu.entry.name[nameMenu.entry.cursor] = ' ';
                }
                else if (key == 0x5a)
                {
                    int rank = page.selection.current + g_SecondaryActorDifficulty * 10;
                    strcpy(reinterpret_cast<char *>(CharacterScores() + 0x1e + rank * 0x1c), nameMenu.entry.name);
                    strcpy(reinterpret_cast<char *>(g_SecondaryGameplayStatistics) + 0x2dde0, nameMenu.entry.name);
                    SetConfigurationMenuState(&page, 3);
                }
            }
            else
                SetConfigurationMenuState(&page, 3);
            g_SoundManagerQueue.QueueEffect(10);
        }

        if (g_InputState.pressed & 0x102)
        {
            if (!nameMenu.entry.noNewScore)
            {
                if (nameMenu.entry.cursor)
                {
                    g_SoundManagerQueue.QueueEffect(11);
                    --nameMenu.entry.cursor;
                    nameMenu.entry.name[nameMenu.entry.cursor] = ' ';
                    return 1;
                }
            }
            else
            {
                SetConfigurationMenuState(&page, 3);
                g_SoundManagerQueue.QueueEffect(10);
            }
        }
        break;
    }
    case 3:
        if (page.time.current >= 6)
        {
            StopMenuAnimation(self, 0x66);
            StopMenuAnimation(self, g_MeshEffectSelection0 + 0x96);
            StopMenuAnimation(self, g_MeshEffectSelection0 * 3 + g_MeshEffectSelection1 + 0x98);
            StopMenuAnimation(self, g_SecondaryActorDifficulty + 0x9e);
            SetConfigurationMenuPage(&page, 15);
        }
        break;
    }
    return 1;
}
