#include "PauseContinueMenu.hpp"
#include "AsciiFormatting.hpp"
#include "RuntimeSurfaces.hpp"
#include "SecondaryReplayState.hpp"
#include "StageMesh.hpp"
#include <time.h>

extern const char g_MenuScoreNameKeys[];
extern const char *g_ReplayCharacterNames[];
extern const char *g_MenuReplayDifficultyAbbreviations[];
extern const char *g_MenuReplayStageAbbreviations[];
extern const char *g_MenuReplayStageNames[];

namespace
{
#pragma pack(push, 4)
struct PauseReplayDisplayHeader
{
    char name[8];
    unsigned char unknown008[4];
    __time64_t timestamp;
    unsigned char unknown014[0x5c - 0x14];
    int character, shot, difficulty, stage;
};

struct PauseRankingRow
{
    long score;
    signed char stage, digit;
    char name[9];
    unsigned char unknown00f;
    __time64_t timestamp;
    float completion;
};

struct PauseRankingEntryView
{
    unsigned char prefix[0x18];
    PauseRankingRow row;
};

// View the same row in successive character groups, from the statistics base plus eight.
struct PauseRankingCharacterRowView
{
    unsigned char prefix[0x10];
    PauseRankingRow row;
    unsigned char nextCharacter[0x68d4 - 0x10 - sizeof(PauseRankingRow)];
};
#pragma pack(pop)
typedef char PauseRankingRowStride[(sizeof(PauseRankingRow) == 0x1c) ? 1 : -1];
typedef char PauseRankingTimeOffset[(offsetof(PauseRankingEntryView, row) + offsetof(PauseRankingRow, timestamp) == 0x28) ? 1 : -1];
typedef char PauseRankingCharacterStride[(sizeof(PauseRankingCharacterRowView) == 0x68d4) ? 1 : -1];

__forceinline const PauseRankingRow &RankingRowForCharacter(const unsigned char *rankingBase, int character, int rowOffset)
{
    const PauseRankingCharacterRowView *sameRow = reinterpret_cast<const PauseRankingCharacterRowView *>(rankingBase + rowOffset);
    return sameRow[character].row;
}

__forceinline AsciiManagerView *TextView(AsciiManagerObject *ascii)
{
    return reinterpret_cast<AsciiManagerView *>(ascii);
}

__forceinline unsigned int RowColor(bool selected)
{
    return selected ? 0xffffff00u : 0xff808080u;
}

__forceinline int RankingCharacter(const int &player, const int &shot)
{
    return player * 3 + shot;
}

__forceinline AnimationVmView *GetPauseBackdrop(RenderBatchView *renderer, AnimationVmId &id)
{
    AnimationVmView *vm = FindAnimationVmById(renderer, id);
    if (!vm) id = AnimationVmId(0);
    return vm;
}

__forceinline bool HasPauseRankDate(const unsigned long &low, const PauseRankingEntryView &record)
{
    const unsigned long *stamp = reinterpret_cast<const unsigned long *>(&record.row.timestamp);
    return (low | stamp[1]) != 0;
}

__forceinline const PauseRankingEntryView &RankingRow(const unsigned char *base, int row)
{
    const int character = g_MeshEffectSelection0 * 3 + g_MeshEffectSelection1;
    const int index = g_SecondaryActorDifficulty * 10 + row;
    return *reinterpret_cast<const PauseRankingEntryView *>(base + character * 0x68d4 + index * 0x1c);
}
}

// 0x42BFE0: draw the editable name at the supplied position and the 13-column
// keyboard at its fixed screen position.
void __stdcall DrawPauseNameEntry(PauseContinueMenuView *self, CameraVector position)
{
    AsciiManagerPrint(TextView(g_AsciiManager), &position.x, "%s", self->name);

    const int cursor = self->namePosition;
    position.x += cursor * 9;
    if (cursor == 8)
        position.x = static_cast<float>(position.x - 9.0);
    AsciiManagerObject *ascii = g_AsciiManager;
    ascii->color = 0xffffff00u;
    AsciiManagerPrint(TextView(ascii), &position.x, "_");

    const float leftMargin = 48.0f;
    ascii = g_AsciiManager;
    ascii->color = 0xffffffffu;
    position.x = leftMargin;
    CameraVector keyPosition = {leftMargin + 64.0f, 320.0f, 0.0f};
    for (int key = 0; key < 91; ++key)
    {
        ascii = static_cast<AsciiManagerObject * volatile &>(g_AsciiManager);
        ascii->color = RowColor(self->keyboard.current == key);
        int glyph;
        if (key < 88) glyph = static_cast<signed char>(g_MenuScoreNameKeys[key]);
        else if (key == 88) glyph = 0x81;
        else glyph = key == 89 ? 0x7f : 0x80;
        AsciiManagerPrint(TextView(ascii), &keyPosition.x, "%c", glyph);
        if (static_cast<unsigned int>(key) % 13 == 12)
        {
            keyPosition.x = leftMargin + 64.0f;
            keyPosition.y = static_cast<float>(keyPosition.y + 16.0);
        }
        else
            keyPosition.x = static_cast<float>(keyPosition.x + 18.0);
    }
    static_cast<AsciiManagerObject * volatile &>(g_AsciiManager)->color = 0xffffffffu;
}

// 0x42C150: pause, continue, and game-over share the replay and ranking views.
int __stdcall DrawPauseSession(PauseContinueMenuView *self)
{
    AsciiManagerObject *ascii = g_AsciiManager;
    RenderBatchView *renderer = g_RenderBatch;
    PauseMenuView &pause = *self;
    ascii->unknown18494 = 1;
    if (GetPauseBackdrop(renderer, pause.backdrop))
    {
        AnimationVmView *vm = GetPauseBackdrop(renderer, pause.backdrop);
        AnimationVmView *child = 0;
        for (AnimationVmNode *node = &vm->drawNode; node; node = node->next)
        {
            if (node->vm->scriptId == 79)
            {
                child = node->vm;
                break;
            }
        }
        if (child != 0)
        {
            RuntimeSurfaceOwnerView &surface = *reinterpret_cast<RuntimeSurfaceOwnerView *>(&g_MainRuntime);
            surface.overlayVm->color = child->color | 0xff000000u;
        }
    }

    switch (pause.state)
    {
    case 9: case 16: case 23:
    {
        CameraVector position;
        position.x = 48.0f;
        int row = 0;
        position.y = 64.0f;
        TitleMenuRecordView **slot = pause.replays;
        position.z = 0.0f;
        for (; row < 25; ++slot)
        {
            ascii->color = RowColor(pause.selection.current == row);
            if (*slot)
            {
                const PauseReplayDisplayHeader *header = static_cast<const PauseReplayDisplayHeader *>((*slot)->buffer018);
                const tm *local = _localtime64(&header->timestamp);
                AsciiManagerPrint(TextView(g_AsciiManager), &position.x,
                    "No.%.2d %s %.2d/%.2d/%.2d %s %s %s", ++row, header->name,
                    local->tm_year % 100, local->tm_mon + 1, local->tm_mday,
                    g_ReplayCharacterNames[header->character * 3 + header->shot],
                    g_MenuReplayDifficultyAbbreviations[header->difficulty],
                    g_MenuReplayStageAbbreviations[header->stage]);
            }
            else
                AsciiManagerPrint(TextView(ascii), &position.x,
                    "No.%.2d -------- --/--/-- ------- - St-", ++row);
            position.y = static_cast<float>(position.y + 15.0);
            ascii = g_AsciiManager;
        }
        ascii->color = 0xffffffffu;
        break;
    }
    case 10: case 17: case 24:
    {
        const int selected = pause.selection.current;
        const int time = pause.time.current;
        CameraVector position;
        position.z = 0.0f;
        if (time < 10)
        {
            const double start = selected * 15.0 + 64.0;
            position.y = static_cast<float>(start + (224.0 - start) * time / 10.0);
        }
        else position.y = 224.0f;
        position.x = 102.0f;
        DrawPauseNameEntry(self, position);

        position.x = 48.0f;
        const PauseReplayDisplayHeader *header = static_cast<const PauseReplayDisplayHeader *>(g_SecondaryReplayCurrent->header);
        const tm *local = _localtime64(&header->timestamp);
        AsciiManagerPrint(TextView(g_AsciiManager), &position.x,
            "No.%.2d          %.2d/%.2d/%.2d %s %s %s", selected + 1,
            local->tm_year % 100, local->tm_mon + 1, local->tm_mday,
            g_ReplayCharacterNames[header->character * 3 + header->shot],
            g_MenuReplayDifficultyAbbreviations[header->difficulty],
            g_MenuReplayStageAbbreviations[g_StageVariant]);
        ascii = g_AsciiManager;
        break;
    }
    case 18: case 25:
    {
        CameraVector position;
        position.x = 48.0f;
        position.z = 0.0f;
        int selected = pause.selection.current;
        position.y = 64.0f;
        AsciiManagerPrint(TextView(ascii), &position.x, "            Score Ranking!!");
        position.y = static_cast<float>(selected * 18.0 + 96.0);
        position.x = 75.0f;
        if (!pause.unknown1f8) DrawPauseNameEntry(self, position);
        else selected = -1;

        position.x = 48.0f;
        position.y = 96.0f;
        for (int row = 0; row < 10;)
        {
            ascii = g_AsciiManager;
            ascii->color = RowColor(row == selected);
            const unsigned char *statistics = g_SecondaryGameplayStatistics;
            const int character = RankingCharacter(g_MeshEffectSelection0, g_MeshEffectSelection1);
            const int groupOffset = character * 0x68d4;
            const int index = g_SecondaryActorDifficulty * 10 + row;
            const int rowOffset = index * sizeof(PauseRankingRow);
            const unsigned char *groupBase = statistics + groupOffset;
            const int rankOffset = rowOffset + groupOffset;
            const unsigned long &low = *reinterpret_cast<const unsigned long *>(statistics + rankOffset + 0x28);
            const PauseRankingEntryView &record = *reinterpret_cast<const PauseRankingEntryView *>(groupBase + rowOffset);
            const unsigned char *rankingBase = statistics + 8;
            if (HasPauseRankDate(low, record))
            {
                const PauseRankingRow &dated = RankingRowForCharacter(rankingBase, character, rowOffset);
                const tm *local = _localtime64(&dated.timestamp);
                const PauseRankingEntryView &display = RankingRow(g_SecondaryGameplayStatistics, row);
                AsciiManagerPrint(TextView(g_AsciiManager), &position.x,
                    "%2d %s %.9ld%d %.2d/%.2d/%.2d %s", ++row,
                    display.row.name, display.row.score, display.row.digit, local->tm_year % 100,
                    local->tm_mon + 1, local->tm_mday, g_MenuReplayStageNames[display.row.stage]);
            }
            else
                AsciiManagerPrint(TextView(ascii), &position.x,
                    "%2d %s %.9ld%d --/--/-- Stage -", ++row,
                    RankingRowForCharacter(rankingBase, character, rowOffset).name, record.row.score, record.row.digit);
            position.y = static_cast<float>(position.y + 18.0);
        }
        ascii = g_AsciiManager;
        ascii->color = 0xffffffffu;
        break;
    }
    }
    ascii->unknown18494 = 0;
    return 1;
}
