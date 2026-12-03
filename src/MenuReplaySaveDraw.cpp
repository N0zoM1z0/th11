#include "MenuController.hpp"
#include "TitleMenuLifecycle.hpp"
#include "TitleMenuRecord.hpp"
#include "SecondaryReplayState.hpp"
#include "AsciiFormatting.hpp"
#include <time.h>

extern const char g_MenuScoreNameKeys[];
extern const char *g_ReplayCharacterNames[];
extern const char *g_ReplayDifficultyNames[];
extern const char *g_MenuReplayStageAbbreviations[];

namespace
{
#pragma pack(push, 4)
struct ReplaySaveRenderHeader
{
    char name[8];
    unsigned char unknown008[4];
    __time64_t timestamp;
    unsigned char unknown014[0x54 - 0x14];
    float slowRate;
    int stageCount, character, shot, difficulty, stage;
};
#pragma pack(pop)

struct ReplaySaveDrawFields
{
    unsigned char unknown000[0x58d4];
    char name[9];
    unsigned char unknown58dd[3];
    int cursor;
    unsigned char unknown58e4[0x59d4 - 0x58e4];
    int selectedSlot;
};

typedef char ReplaySaveDrawSlotOffset[(offsetof(ReplaySaveDrawFields, selectedSlot) == 0x59d4) ? 1 : -1];

__forceinline AsciiManagerView *ReplaySaveText(AsciiManagerObject *ascii)
{
    return reinterpret_cast<AsciiManagerView *>(ascii);
}

__forceinline unsigned int ReplaySaveRowColor(bool selected)
{
    return selected ? 0xffffff00u : 0xff808080u;
}

// The two views use the same timestamp, shot, difficulty and rate columns.
__forceinline void PrintReplaySaveRow(const float *position, int number, const char *name,
    const ReplaySaveRenderHeader *header, const tm *local, const char *stage)
{
    AsciiManagerPrint(ReplaySaveText(g_AsciiManager), position,
        "No.%.2d %s %.2d/%.2d/%.2d %.2d:%.2d %s %s %s %2.1f%%",
        number, name, local->tm_year % 100, local->tm_mon + 1, local->tm_mday,
        local->tm_hour, local->tm_min, g_ReplayCharacterNames[header->character * 3 + header->shot],
        g_ReplayDifficultyNames[header->difficulty], stage, static_cast<double>(header->slowRate));
}

__forceinline void DrawReplaySaveKeyboard(const SecondaryDebugSelectionView &keyboard)
{
    float position[3];
    AsciiManagerObject *ascii = g_AsciiManager;
    position[0] = 212.0f;
    position[1] = 360.0f;
    position[2] = 0.0f;
    ascii->color = 0xffffffffu;
    for (int key = 0; key < 91; ++key)
    {
        ascii = g_AsciiManager;
        ascii->color = ReplaySaveRowColor(keyboard.current == key);
        int glyph;
        if (key < 88) glyph = static_cast<signed char>(g_MenuScoreNameKeys[key]);
        else if (key == 88) glyph = 0x81;
        else glyph = key == 89 ? 0x7f : 0x80;
        AsciiManagerPrint(ReplaySaveText(ascii), position, "%c", glyph);
        if (static_cast<unsigned int>(key) % 13 == 12)
        {
            position[0] = 212.0f;
            position[1] = static_cast<float>(position[1] + 16.0);
        }
        else
            position[0] = static_cast<float>(position[0] + 18.0);
    }
    g_AsciiManager->color = 0xffffffffu;
}
}

// 0x440520: draw numbered saves in state 2 and the replay name editor in state 3.
int __stdcall DrawMenuPage0F(MenuControllerView *self)
{
    const TitleMenuView &title = *reinterpret_cast<const TitleMenuView *>(self);
    const ReplaySaveDrawFields &save = *reinterpret_cast<const ReplaySaveDrawFields *>(self);
    float position[3];
    switch (self->page.state)
    {
    case 2:
    {
        position[0] = 58.0f;
        AsciiManagerObject *ascii = g_AsciiManager;
        ascii->unknown18494 = 1;
        position[1] = 80.0f;
        position[2] = 0.0f;
        TitleMenuRecordView *const *slot = title.records;
        for (int row = 0; row < 25; ++slot)
        {
            ascii = g_AsciiManager;
            ascii->color = ReplaySaveRowColor(self->page.selection.current == row);
            if (*slot)
            {
                const ReplaySaveRenderHeader *header = static_cast<const ReplaySaveRenderHeader *>((*slot)->buffer018);
                const tm *local = _localtime64(&header->timestamp);
                PrintReplaySaveRow(position, ++row, header->name, header, local,
                    g_MenuReplayStageAbbreviations[header->stage]);
            }
            else
                AsciiManagerPrint(ReplaySaveText(ascii), position,
                    "No.%.2d -------- --/--/-- --:-- ------- ------- --- ---%%", ++row);
            position[1] = static_cast<float>(position[1] + 15.0);
        }
        break;
    }
    case 3:
    {
        position[0] = 58.0f;
        position[1] = 240.0f;
        position[2] = 0.0f;
        int row = save.selectedSlot;
        if (self->page.time.current < 10)
            position[1] = static_cast<float>(240.0 +
                (row * 15 + 80 - 240.0) * (10.0 - self->page.time.fraction) / 10.0);

        const ReplaySaveRenderHeader *header = static_cast<const ReplaySaveRenderHeader *>(g_SecondaryReplayCurrent->header);
        const tm *local = _localtime64(&header->timestamp);
        PrintReplaySaveRow(position, ++row, "        ", header, local, g_MenuReplayStageAbbreviations[8]);

        if (self->page.time.current >= 10)
        {
            float namePosition[3];
            AsciiManagerObject *ascii = g_AsciiManager;
            ascii->color = 0xffffffffu;
            namePosition[0] = 112.0f;
            namePosition[1] = 240.0f;
            namePosition[2] = 0.0f;
            AsciiManagerPrint(ReplaySaveText(ascii), namePosition, "%s", save.name);

            int cursor = save.cursor;
            namePosition[0] = static_cast<float>(cursor * 9 + 112.0);
            if (cursor == 8) namePosition[0] = static_cast<float>(namePosition[0] - 9.0);
            ascii = g_AsciiManager;
            ascii->color = 0xffffff00u;
            AsciiManagerPrint(ReplaySaveText(ascii), namePosition, "_");
            DrawReplaySaveKeyboard(title.replaySelection);
            break;
        }
        g_AsciiManager->color = 0xffffffffu;
        goto finish;
    }
    default:
        return 1;
    }
    g_AsciiManager->color = 0xffffffffu;
finish:
    g_AsciiManager->unknown18494 = 0;
    return 1;
}
