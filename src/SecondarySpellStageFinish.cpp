#include "SecondarySpellStage.hpp"
#include "SecondaryActorRuntime.hpp"
#include "SecondaryPattern.hpp"
#include "MeshEffects.hpp"

#include "RuntimeGameRewards.hpp"
#include "SecondaryGameplay.hpp"
#include "SecondaryReplayState.hpp"

namespace
{
struct CompletionRecordView
{
    unsigned char unknown000[0x80];
    int successful;
    unsigned char unknown084[0x90 - 0x84];
};

typedef char CompletionRecordSize[(sizeof(CompletionRecordView) == 0x90) ? 1 : -1];

struct CompletionStatisticsView
{
    __forceinline CompletionRecordView *CharacterRecords(int character, int shot)
    {
        const unsigned int category = static_cast<unsigned int>(character * 3 + shot);
        return reinterpret_cast<CompletionRecordView *>(
            reinterpret_cast<unsigned char *>(this) + category * 0x68d4u + 0x66c);
    }

    __forceinline CompletionRecordView *SharedRecords()
    {
        return reinterpret_cast<CompletionRecordView *>(
            reinterpret_cast<unsigned char *>(this) + 0x27b64);
    }
};

struct SpellFinishGameValues
{
    int unknown000, score;
    unsigned char unknown008[0x30 - 8];
    int character, shot;
};

__forceinline SpellFinishGameValues &Values()
{
    return *reinterpret_cast<SpellFinishGameValues *>(&g_SecondaryHostSelectionState);
}

__forceinline void IncrementCompletionRecord(CompletionRecordView *record)
{
    if (record->successful < 99999)
        ++record->successful;
}

__forceinline void ReleaseStagePositionAnimation(unsigned int *id)
{
    ReleaseSecondaryAnimation(AnimationVmId(*id));
    *id = 0;
}
}

// Full original TH11 0x40CD60..0x40CEAE. The native tests stage flags
// on the existing singleton, signals all three follower VMs, publishes
// the score and counts the completed spell in two independent records.
void __stdcall FinishSecondarySpellStage()
{
    SecondarySpellStageView *stage =
        reinterpret_cast<SecondarySpellStageView *>(g_MeshEffectSpell);
    if (!(stage->flags & 1u))
        return;

    g_StagePrimary->flags2ff0 |= 1u;

    SignalSecondaryAnimation(&stage->followerIds[0]);
    SignalSecondaryAnimation(&stage->followerIds[1]);
    SignalSecondaryAnimation(&stage->followerIds[2]);

    // Native clears both active and pending effect bits before the release.
    stage->flags &= ~0x21u;
    ReleaseStagePositionAnimation(&stage->positionVmId);

    if (stage->flags & 2u)
    {
        const int bonus = stage->score / 10;
        Values().score = static_cast<int>(
            static_cast<unsigned int>(Values().score) +
            static_cast<unsigned int>(bonus));
        if (Values().score >= 1000000000)
            Values().score = 999999999;
        ShowRuntimeGameReward(g_SecondaryActorHud, 0, stage->score);

        if (g_SecondaryReplayCurrent->mode != 1)
        {
            CompletionRecordView *first =
                reinterpret_cast<CompletionStatisticsView *>(g_SecondaryGameplayStatistics)->
                    CharacterRecords(Values().character, Values().shot);
            IncrementCompletionRecord(first + stage->spellIndex);

            CompletionRecordView *second =
                reinterpret_cast<CompletionStatisticsView *>(g_SecondaryGameplayStatistics)->SharedRecords();
            IncrementCompletionRecord(second + stage->spellIndex);
        }
        g_SoundManagerQueue.QueueEffect(0x2d);
    }
    else
    {
        ShowRuntimeGameReward(g_SecondaryActorHud, 1, 0);
    }
}
