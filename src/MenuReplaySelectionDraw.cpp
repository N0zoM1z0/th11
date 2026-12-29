#include "MenuController.hpp"
#include "TitleMenuLifecycle.hpp"
#include "TitleMenuRecord.hpp"
#include "AsciiFormatting.hpp"
#include <string.h>
#include <time.h>

extern const char *g_ReplayCharacterNames[];
extern const char *g_ReplayDifficultyNames[];
extern const char *g_MenuReplayStageNames[];
extern const char *g_MenuReplayStageAbbreviations[];
extern const char *g_MenuReplayListFormats[];
extern char g_MenuReplayUserLabel[5];

namespace
{
#pragma pack(push, 4)
struct ReplayDisplayHeader
{
    char name[8];
    unsigned char unknown008[4];
    __time64_t timestamp;
    int score;
    unsigned char unknown018[0x54 - 0x18];
    float slowRate;
    int stageCount, character, shot, difficulty, lastStage, scoreDigit;
};
#pragma pack(pop)
typedef char ReplayDisplayHeaderSize[(sizeof(ReplayDisplayHeader) == 0x70) ? 1 : -1];
typedef char ReplayDisplayTimeOffset[(offsetof(ReplayDisplayHeader, timestamp) == 0xc) ? 1 : -1];
typedef char ReplayDisplaySlowRateOffset[(offsetof(ReplayDisplayHeader, slowRate) == 0x54) ? 1 : -1];

struct ReplayStageScoreView
{
    unsigned char unknown000[0xc];
    int score;
    unsigned char unknown010[0x28 - 0x10];
    int digit;
};

__forceinline const void *StageHeaderAt(const TitleMenuRecordView *record, int offset)
{
    return *reinterpret_cast<void *const *>(reinterpret_cast<const unsigned char *>(record) + offset);
}

__forceinline const ReplayDisplayHeader *ReplayHeader(const TitleMenuRecordView *record)
{
    return static_cast<const ReplayDisplayHeader *>(record->buffer018);
}

__forceinline const char *ReplayUserLabel(const TitleMenuRecordView *record)
{
    const char *filename = reinterpret_cast<const char *>(record) + 0x1dc;
    memcpy(g_MenuReplayUserLabel, filename + 7, 4);
    g_MenuReplayUserLabel[4] = '\0';
    return g_MenuReplayUserLabel;
}

__forceinline AsciiManagerView *ReplayText()
{
    return reinterpret_cast<AsciiManagerView *>(g_AsciiManager);
}

__forceinline unsigned int ReplayRowColor(bool selected)
{
    return selected ? 0xffffff00u : 0xff808080u;
}

// Header rows differ only in the first displayed column: file number or
// the four characters following "th11_ud" in the user replay filename.
template<typename Label>
__forceinline void PrintReplayHeader(const float *position, const char *format, Label label,
    const ReplayDisplayHeader *header, const tm *local)
{
    AsciiManagerPrint(ReplayText(), position, format, label, header->name,
        local->tm_year % 100, local->tm_mon + 1, local->tm_mday,
        local->tm_hour, local->tm_min,
        g_ReplayCharacterNames[header->character * 3 + header->shot],
        g_ReplayDifficultyNames[header->difficulty],
        g_MenuReplayStageAbbreviations[header->lastStage],
        static_cast<double>(header->slowRate));
}
}

// 0x43E2F0..0x43E78E: replay list and stage/score detail.
int __stdcall DrawMenuPage0B(MenuControllerView *self)
{
    TitleMenuView &menu = *reinterpret_cast<TitleMenuView *>(self);
    const int &group = menu.selections[2].current;
    const int &selected = *reinterpret_cast<const int *>(
        reinterpret_cast<const unsigned char *>(self) + 0x59d4);

    switch (self->page.state)
    {
    case 4:
    {
        float position[3] = {58.0f, 80.0f, 0.0f};
        const ReplayDisplayHeader *header = ReplayHeader(menu.records[selected]);
        if (self->page.time.current < 10)
            position[1] = static_cast<float>(80.0 + (selected % 25 * 15) *
                (10.0 - self->page.time.fraction) / 10.0);
        g_AsciiManager->unknown18494 = 1;
        const tm *local = _localtime64(&header->timestamp);
        if (!group)
            PrintReplayHeader(position, g_MenuReplayListFormats[0], selected + 1, header, local);
        else
        {
            const char *label = ReplayUserLabel(menu.records[selected]);
            PrintReplayHeader(position, g_MenuReplayListFormats[2], label, header, local);
        }

        if (self->page.time.current >= 10)
        {
            const int headerBase = offsetof(TitleMenuRecordView, stages) +
                offsetof(ReplayRecordStageLink, stageHeader);
            const int stride = sizeof(ReplayRecordStageLink);
            position[0] = 220.0f;
            int stage = 1;
            position[1] = 128.0f;
            int headerOffset = headerBase + stride;
            for (; headerOffset < headerBase + 8 * stride; ++stage, headerOffset += stride)
            {
                g_AsciiManager->color = ReplayRowColor(self->page.selection.current == stage - 1);
                const TitleMenuRecordView *record = menu.records[selected];
                if (!StageHeaderAt(record, headerOffset))
                    AsciiManagerPrint(ReplayText(), position,
                        "%s  ---------", g_MenuReplayStageNames[stage]);
                else
                {
                    const ReplayStageScoreView *next;
                    if (stage < 6 && (next = static_cast<const ReplayStageScoreView *>(
                        StageHeaderAt(record, headerOffset + stride))))
                        AsciiManagerPrint(ReplayText(), position, "%s  %.8d%d",
                            g_MenuReplayStageNames[stage], next->score, next->digit);
                    else
                        AsciiManagerPrint(ReplayText(), position, "%s  %.8d%d",
                            g_MenuReplayStageNames[stage], header->score, header->scoreDigit);
                }
                position[1] = static_cast<float>(position[1] + 18.0);
            }
        }
        g_AsciiManager->color = 0xffffffffu;
        g_AsciiManager->unknown18494 = 0;
        break;
    }
    case 2:
    {
        g_AsciiManager->unknown18494 = 1;
        float position[3] = {58.0f, 80.0f, 0.0f};
        int index = group * 25;
        if (index < index + 25)
        {
            int number = index + 1;
            TitleMenuRecordView *const *record = &menu.records[index];
            do
            {
                g_AsciiManager->color = ReplayRowColor(self->page.selection.current == index % 25);
                if (*record)
                {
                    const ReplayDisplayHeader *header = ReplayHeader(*record);
                    const tm *local = _localtime64(&header->timestamp);
                    if (!group)
                        PrintReplayHeader(position, g_MenuReplayListFormats[0], number, header, local);
                    else
                    {
                        const char *label = ReplayUserLabel(*record);
                        PrintReplayHeader(position, g_MenuReplayListFormats[2], label, header, local);
                    }
                }
                else
                    AsciiManagerPrint(ReplayText(), position,
                        g_MenuReplayListFormats[group ? 3 : 1], number);
                position[1] = static_cast<float>(position[1] + 15.0);
                ++record;
                ++number;
                ++index;
            } while (index < (group + 1) * 25);
        }
        g_AsciiManager->color = 0xffffffffu;
        g_AsciiManager->unknown18494 = 0;
        break;
    }
    }
    return 1;
}
