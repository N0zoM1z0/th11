#include "GameInf.hpp"
#include "SecondarySpellStage.hpp"
#include "SecondaryActorRuntime.hpp"
#include "FrameClock.hpp"
#include <math.h>

// Native globals: the attempt records are loaded through the same table
// initialized at 0x40C650. The stage runtime selector at 0x4A8E88
// controls whether to write a new code or read a replayed code.
struct SpellRecordStatusView;
extern SpellRecordStatusView *g_StageSpellRecordStatus;     // 0x004A8EB8
extern int g_StageSpellDifficulty;                        // 0x004A5728

namespace
{
struct SpellCompletionTimeRecord
{
    __forceinline int &Code(int index)
    { return reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(this) + 0x3c)[index]; }
};
struct SpellCompletionTimeTables
{
    __forceinline SpellCompletionTimeRecord *Record(int index)
    { return reinterpret_cast<SpellCompletionTimeRecord **>(this)[index]; }
};

__forceinline int CompletionCode(int seconds, int hundredths)
{
    // Native x86 arithmetic wraps in 32 bits before the final signed
    // remainder. Do not reduce this to a supposedly equivalent decimal
    // encoding with different overflow behavior.
    unsigned int value = (static_cast<unsigned int>(hundredths) + static_cast<unsigned int>(seconds)) * 1000u;
    value += static_cast<unsigned int>(seconds) + 0x5632u;
    value *= 100u;
    return static_cast<int>(value +
        static_cast<unsigned int>((hundredths + 33) % 100));
}
}

// 0x40C310..0x40C47F: settle the high-resolution clock and encode the record.
void __stdcall SettleSecondarySpellStageTime()
{
    SecondarySpellStageView *stage =
        reinterpret_cast<SecondarySpellStageView *>(g_MeshEffectSpell);
    const unsigned int flags = stage->flags;
    if (flags & 1u)
    {
        if (!(flags & 0x40u))
        {
            stage->clockStarted = GetFrameClockSeconds();
            stage->flags |= 0x40u;
        }
        return;
    }
    if (!(flags & 0x40u))
        return;

    stage->frameCountAtFinish = stage->activeFrames;
    const double elapsed = GetFrameClockSeconds() - stage->clockStarted;
    // The owner publishes both the raw elapsed value and the residue subtraction.
    stage->roundedElapsed = elapsed;
    const double residue = fmod(elapsed, 0.0167);
    stage->roundedElapsed = elapsed - residue;
    if (residue >= 0.00835)
        stage->roundedElapsed += 0.0167;

    const double whole = floor(stage->roundedElapsed);
    int seconds = static_cast<int>(whole);
    if (seconds >= 1000)
        seconds = 999;
    const int hundredths = static_cast<int>(
        (stage->roundedElapsed - whole) * 100.0);

    stage->roundedElapsed = 0.0;
    stage->flags &= ~0x40u;
    stage->recordCode = CompletionCode(seconds, hundredths);

    const int slot = stage->recordIndex;
    if (g_Game->mode == 0)
    {
        SpellCompletionTimeRecord *record =
            reinterpret_cast<SpellCompletionTimeTables *>(g_StageSpellRecordStatus)->
                Record(0x7 + g_StageSpellDifficulty);
        record->Code(slot) = stage->recordCode;
    }
    else
    {
        SpellCompletionTimeRecord *record =
            reinterpret_cast<SpellCompletionTimeTables *>(g_StageSpellRecordStatus)->
                Record(g_StageSpellDifficulty * 9 + 0x2d);
        stage->recordCode = record->Code(slot);
        if (CheckSecondarySpellRecordCode(stage))
            stage->recordCode = 0x06ae9c24;
    }
    ++stage->recordIndex;
}
