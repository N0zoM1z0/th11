#include "RuntimeReplaySceneRestore.hpp"
#include "SecondaryReplayState.hpp"
#include "SecondaryActorInstructionControl.hpp"
#include "Random.hpp"
#include "MainRuntime.hpp"
#include <new>
#include <string.h>

extern RandomStateView g_TextRandomState;

namespace
{
struct SceneReplayStage
{
    short stage;
    unsigned short seed;
    unsigned char unknown004[8];
    int score;
    unsigned short power, unknown012;
    int value;
    unsigned short lives, bombs;
    unsigned int flags;
    unsigned char unknown020[8];
    unsigned int bonus, extraScore;
    unsigned char unknown030[0x8c - 0x30];
    unsigned int sourceMode : 1;
    unsigned int : 31;

    SceneReplayStage() { memset(this, 0, sizeof(*this)); }
};
typedef char SceneReplayStageSize[(sizeof(SceneReplayStage) == 0x90) ? 1 : -1];

struct ReplayGameValues
{
    int highScore, score, power, unknown00c, value;
    unsigned char unknown014[0x38 - 0x14];
    int lives;
    unsigned char unknown03c[0x48 - 0x3c];
    unsigned int stage;
    unsigned char unknown04c[0x5c - 0x4c];
    unsigned int bonus;
    int unknown060;
    unsigned int flags;
    int maximumPower, powerUnit;
    unsigned int extraScore;
};

__forceinline ReplayGameValues &Values()
{
    return *reinterpret_cast<ReplayGameValues *>(&g_SecondaryHostSelectionState);
}

__forceinline unsigned int &CurrentStage()
{
    return *reinterpret_cast<unsigned int *>(
        reinterpret_cast<unsigned char *>(&g_SecondaryHostSelectionState) + 0x48);
}

__forceinline void ResetRandomCalls(RandomStateView *random)
{
    random->calls = 0;
}

__forceinline unsigned int &ReplayMode()
{
    return *reinterpret_cast<unsigned int *>(
        reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0x564);
}
}

// 0x436F30: create a fresh stage record or restore its playback state.
void __cdecl RestoreRuntimeReplaySceneState()
{
    ReplayStateView *state = g_SecondaryReplayCurrent;
    if (state->mode == 0)
    {
        state->stages[CurrentStage()] = new SceneReplayStage;
        SceneReplayStage *stage = static_cast<SceneReplayStage *>(state->stages[CurrentStage()]);
        stage->seed = g_TextRandomState.seed;
        ResetRandomCalls(&g_TextRandomState);
        stage->stage = static_cast<short>(CurrentStage());
        stage->sourceMode = ReplayMode();
    }
    else if (state->mode == 1)
    {
        ReplayRecordStageLink *link = &state->stageLinks[CurrentStage()];
        SceneReplayStage *stage = static_cast<SceneReplayStage *>(link->stageHeader);
        link->eventsBeginCopy = link->eventsBegin;
        link->eventsEndCopy = link->eventsEnd;
        link->unknown014 = 0;
        g_TextRandomState.seed = stage->seed;
        ResetRandomCalls(&g_TextRandomState);
        Values().score = stage->score;
        Values().power = static_cast<short>(stage->power);
        if (Values().power > Values().maximumPower)
            Values().power = Values().maximumPower;
        Values().value = static_cast<int>(static_cast<unsigned int>(stage->value) * 100u);
        Values().lives = static_cast<short>(stage->lives);
        Values().flags = stage->flags;
        Values().bonus = stage->bonus;
        Values().extraScore = static_cast<SceneReplayStage *>(
            state->stageLinks[CurrentStage()].stageHeader)->extraScore;
    }
}
