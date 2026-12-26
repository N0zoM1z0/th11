#include "ReplayLeaderboardInitialization.hpp"
#include "MainRuntime.hpp"
#include "Random.hpp"
#include <string.h>

extern signed char g_ReplayScoreCharacterClass[180];
extern const char g_ReplayScoreEmptyName[9];
extern const char g_ReplaySeedEmptyName[9];
extern RandomStateView g_TextRandomState;

namespace
{
template <typename T> __forceinline T &At(void *base, unsigned int offset)
{
    return *reinterpret_cast<T *>(reinterpret_cast<unsigned char *>(base) + offset);
}

// The original inline generator takes and releases the exact runtime random
// critical section around every sampled word, even for a single table fill.
__forceinline unsigned short NextSeedWord()
{
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[10]);
        ++g_MainRuntime.criticalDepth[10];
    }
    ++g_TextRandomState.calls;
    unsigned short value = (g_TextRandomState.seed ^ 0x9630) - 0x6553;
    g_TextRandomState.seed = (value >> 14) + (value << 2);
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[10]);
        --g_MainRuntime.criticalDepth[10];
    }
    return g_TextRandomState.seed;
}
}

struct ReplayScoreRecordCell { int index; int characterClass; unsigned char unknown08[0x88]; };
struct ReplayScoreRecordArchive { unsigned char unknown000[0x6ec]; ReplayScoreRecordCell cells[35][5]; };

// Full native 0x437550..0x437657: CR score archive initialization, 5x10
// descending-score cells and a separate 35x5-character index name table.
void __fastcall InitializeReplayScoreArchive(ReplayScoreArchiveView *self)
{
    memset(self, 0, sizeof(*self));
    At<unsigned short>(self, 0) = 0x5243;
    At<unsigned short>(self, 2) = 0;
    At<unsigned int>(self, 8) = sizeof(*self);

    unsigned char *entry = self->bytes + 0x14;
    int group = 5;
    for (; group != 0; --group)
    {
        int score = 1000000;
        do
        {
            *reinterpret_cast<int *>(entry - 4) = score;
            entry[0] = 1;
            *reinterpret_cast<unsigned int *>(entry + 2) =
                *reinterpret_cast<const unsigned int *>(g_ReplayScoreEmptyName);
            *reinterpret_cast<unsigned int *>(entry + 6) =
                *reinterpret_cast<const unsigned int *>(g_ReplayScoreEmptyName + 4);
            entry[10] = g_ReplayScoreEmptyName[8];
            *reinterpret_cast<int *>(entry + 0x0c) = 0;
            *reinterpret_cast<int *>(entry + 0x10) = 0;
            entry[1] = 0;
            score -= 100000;
            entry += 0x1c;
        } while (score > 0);
    }

    ReplayScoreRecordArchive *archive = reinterpret_cast<ReplayScoreRecordArchive *>(self);
    for (int row = 0; row < 35; ++row)
        for (int column = 0; column < 5; ++column)
        {
            archive->cells[row][column].index = row * 5 + column;
            archive->cells[row][column].characterClass = g_ReplayScoreCharacterClass[row * 5 + column];
        }
}

// Full native 0x437660..0x437736: ST archive with 512 random sample words
// written after a 0x46-byte header. No random seed reset occurs here.
void __fastcall InitializeReplaySeedArchive(ReplaySeedArchiveView *self)
{
    memset(self, 0, sizeof(*self));
    At<unsigned short>(self, 0) = 0x5453;
    At<unsigned short>(self, 2) = 0;
    At<unsigned int>(self, 8) = sizeof(*self);
    memcpy(&At<char>(self, 0xc), g_ReplaySeedEmptyName, 9);
    unsigned short *cursor = &At<unsigned short>(self, 0x46);
    int remaining = 512;
    do
    {
        *cursor = NextSeedWord();
        ++cursor;
    } while (--remaining != 0);
}
