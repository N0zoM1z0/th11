#include "MenuController.hpp"
#include "TitleMenuLifecycle.hpp"
#include "AsciiFormatting.hpp"
#include <time.h>

extern const char *g_MenuReplayStageNames[];
extern const char g_MenuScoreNameKeys[];

namespace
{
#pragma pack(push, 4)
struct ScoreNameRowView
{
    long score;
    signed char stage, digit;
    char name[9];
    unsigned char unknown00f;
    __time64_t timestamp;
    float completion;
};
#pragma pack(pop)
typedef char ScoreNameRowSize[(sizeof(ScoreNameRowView) == 0x1c) ? 1 : -1];

struct ScoreNameDrawView
{
    unsigned char unknown000[0x58d4];
    char name[9];
    unsigned char unknown58dd[3];
    int cursor, noNewScore;
};

__forceinline const ScoreNameRowView &ScoreNameRow(int offset)
{
    return *reinterpret_cast<const ScoreNameRowView *>(g_SecondaryGameplayStatistics +
        (g_MeshEffectSelection0 * 3 + g_MeshEffectSelection1) * 0x68d4 + offset + 0x18);
}

struct ScoreNameEntryView
{
    unsigned char prefix[0x18];
    ScoreNameRowView row;
};

// The same row in successive character groups, relative to the statistics header.
struct ScoreNameCharacterView
{
    unsigned char prefix[0x10];
    ScoreNameRowView row;
    unsigned char next[0x68d4 - 0x10 - sizeof(ScoreNameRowView)];
};
typedef char ScoreNameCharacterStride[(sizeof(ScoreNameCharacterView) == 0x68d4) ? 1 : -1];

__forceinline int ScoreCharacterIndex(const int &player, const int &shot)
{
    return player * 3 + shot;
}

__forceinline bool ScoreNameHasDate(const unsigned long &low, const ScoreNameEntryView &record)
{
    return (low | reinterpret_cast<const unsigned long *>(&record.row.timestamp)[1]) != 0;
}

__forceinline AsciiManagerView *ScoreNameText(AsciiManagerObject *ascii)
{
    return reinterpret_cast<AsciiManagerView *>(ascii);
}
}

// 0x43FC50..0x43FF9B: draw ten score records and, for a new score, the
// editable name, cursor, and 13-column character grid.
int __stdcall DrawMenuPage0E(MenuControllerView *self)
{
    switch (self->page.state)
    {
    case 2:
    {
        const ScoreNameDrawView &entry = *reinterpret_cast<const ScoreNameDrawView *>(self);
        const TitleMenuView &title = *reinterpret_cast<const TitleMenuView *>(self);
        AsciiManagerObject *ascii = g_AsciiManager;
        float position[3] = {48.0f, 160.0f, 0.0f};
        int offset = g_SecondaryActorDifficulty * 0x118;
        int row = 0;
        ascii->unknown18494 = 1;
        for (int shade = 255; shade > 95; shade -= 16)
        {
            ascii = g_AsciiManager;
            if (entry.noNewScore)
                ascii->color = 0xff0000ffu | shade << 16 | shade << 8;
            else
                ascii->color = self->page.selection.current == row ? 0xffffffffu : 0xff404040u;

            const unsigned char *statistics = g_SecondaryGameplayStatistics;
            const int character = ScoreCharacterIndex(g_MeshEffectSelection0, g_MeshEffectSelection1);
            const int groupOffset = character * 0x68d4;
            const int rankOffset = offset + groupOffset;
            const unsigned long &low = *reinterpret_cast<const unsigned long *>(statistics + rankOffset + 0x28);
            const ScoreNameEntryView &rowEntry = *reinterpret_cast<const ScoreNameEntryView *>(statistics + groupOffset + offset);
            const ScoreNameRowView &record = rowEntry.row;
            if (ScoreNameHasDate(low, rowEntry))
            {
                const ScoreNameCharacterView *sameRow = reinterpret_cast<const ScoreNameCharacterView *>(statistics + 8 + offset);
                const tm *local = _localtime64(&sameRow[character].row.timestamp);
                const ScoreNameRowView &draw = ScoreNameRow(offset);
                AsciiManagerPrint(ScoreNameText(g_AsciiManager), position,
                    "%2d  %s  %9ld%d  %.4d/%.2d/%.2d %.2d:%.2d  %s  %2.1f%%",
                    ++row, draw.name, draw.score, draw.digit,
                    local->tm_year + 1900, local->tm_mon + 1, local->tm_mday,
                    local->tm_hour, local->tm_min, g_MenuReplayStageNames[draw.stage],
                    static_cast<double>(draw.completion));
            }
            else
            {
                // The native call still passes completion with the placeholder format.
                AsciiManagerPrint(ScoreNameText(ascii), position,
                    "%2d  %s  %9ld%d  ----/--/-- --:--  Stage -  ---%%",
                    ++row, record.name, record.score, record.digit,
                    static_cast<double>(record.completion));
            }
            offset += 0x1c;
            position[1] = static_cast<float>(position[1] + 18.0);
        }

        if (!entry.noNewScore)
        {
            ascii = g_AsciiManager;
            ascii->color = 0xffffffffu;
            position[0] = 84.0f;
            position[1] = static_cast<float>(18.0 * self->page.selection.current + 160.0);
            position[2] = 0.0f;
            AsciiManagerPrint(ScoreNameText(ascii), position, "%s", entry.name);

            int cursor = entry.cursor;
            position[0] = static_cast<float>(cursor * 9 + 84.0);
            if (cursor == 8) position[0] = static_cast<float>(position[0] - 9.0);
            ascii = g_AsciiManager;
            ascii->color = 0xffffff00u;
            AsciiManagerPrint(ScoreNameText(ascii), position, "_");

            ascii = g_AsciiManager;
            position[0] = 212.0f;
            position[1] = 360.0f;
            position[2] = 0.0f;
            ascii->color = 0xffffffffu;
            for (int key = 0; key < 91; ++key)
            {
                ascii = static_cast<AsciiManagerObject * volatile &>(g_AsciiManager);
                ascii->color = title.replaySelection.current == key ? 0xffffff00u : 0xff808080u;
                int glyph;
                if (key < 0x58) glyph = static_cast<signed char>(g_MenuScoreNameKeys[key]);
                else if (key == 0x58) glyph = 0x81;
                else glyph = key == 0x59 ? 0x7f : 0x80;
                AsciiManagerPrint(ScoreNameText(ascii), position, "%c", glyph);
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
        break;
    }
    }
    return 1;
}
