#include "RuntimeGameLifetime.hpp"
#include "RuntimeGameSceneTiming.hpp"
#include "RuntimeGameHelpers.hpp"
#include "RuntimeGameObjectReset.hpp"
#include "RuntimePrompts.hpp"
#include "SecondaryGameplay.hpp"
#include "SecondaryDebugHudLifetime.hpp"
#include "SecondaryAuxiliaryOwner.hpp"
#include "SecondarySpellStageOwned.hpp"
#include "ReplayHeaderStorageInitialization.hpp"
#include "ReplayRecordFactories.hpp"
#include "ReplayFileBrowserLifetime.hpp"
#include "StageAuxiliary.hpp"
#include "Bullet.hpp"
#include "Item.hpp"
#include "Laser.hpp"
#include "HintLifetime.hpp"
#include "PauseContinueMenu.hpp"
#include "MusicWaveRequest.hpp"
#include "SoundQueue.hpp"
#include "ChainRegistration.hpp"
#include "StageScript.hpp"
#include <new>
#include <string.h>

SecondaryPlayerControllerView *__cdecl CreateSecondaryPlayerController();
SecondaryMasterView *__stdcall CreateSecondaryMaster(const char *filename);
PauseContinueMenuView *__cdecl CreatePauseSession();
int __stdcall InitializeSecondaryDebugHudVisuals(SecondaryDebugHudOwned *hud);
void __cdecl RestoreRuntimeReplaySceneState();
extern unsigned int g_ReplayModeFlags;
extern int g_RuntimeInitialPlayerValues[5], g_RuntimeMaximumPlayerValues[5];
extern int g_TitleMenuInitializationState;
extern void (__cdecl *g_RuntimePrimaryPostDraw)();
extern void (__cdecl *g_RuntimeSecondaryPostDraw)();
struct PauseRecordTimingView;
extern PauseRecordTimingView *g_PauseRecordTiming;

namespace
{
struct GameSceneView
{
    unsigned int unknown000;
    int stageId;
    ChainElement *update, *draw;
    StageTimerView time;
    ReplayHeaderStorageView settings;
    unsigned int flags;
    unsigned char unknown064[0x74 - 0x64];
    int mode;
};

struct GameSceneState
{
    int highScore, score, power, unknown00c;
    int playerValue, gaugeValue, gaugeValue2;
    StageTimerView gaugeTime;
    int character, shot, lives, fragments, difficulty, unknown044;
    unsigned int stage;
    int previousStage;
    unsigned int selection;
    int frame0, frame1;
    unsigned int shotType;
    int stageLives, lifeValue, maximumPower, powerUnit;
    unsigned int extraScore;
    int collisions;
    unsigned int flags;
    int unknown07c, unknown080, initialLives, initialPlayerValue, maximumPlayerValue;
};

struct SceneRuntimeView
{
    unsigned char unknown000[0x1bc];
    AnimationVmView *loadingVm;
    unsigned char unknown1c0[8];
    ReplayHeaderStorageView settings;
};

struct SceneSelectionView
{
    int stageId;
    const char *stageFile;
    unsigned int unknown008;
    const char *actorFile;
    const char *music[2];
};

struct SceneStatisticsRecord
{
    unsigned char unknown000[0x18];
    int highScore;
    unsigned char unknown01c;
    signed char lives;
    unsigned char unknown01e[0x118 - 0x1e];
};

struct SceneStatisticsGroup
{
    SceneStatisticsRecord records[5];
    unsigned char unknown578[0x590 - 0x578];
    int played;
    unsigned char unknown594[0x68d4 - 0x594];
};

#pragma pack(push, 4)
struct SceneTimingView
{
    unsigned char unknown000[0x24];
    double elapsed, limit;
};
#pragma pack(pop)

struct GameSceneChain : ChainElement
{
    GameSceneChain()
    {
        flags &= ~1u;
        callback = 0;
        unknown0c = 0;
        auxiliaryCallback = 0;
        priority = 0;
        link.element = this;
        link.next = 0;
        link.previous = 0;
    }
};

__forceinline GameSceneState &State()
{
    return *reinterpret_cast<GameSceneState *>(&g_SecondaryHostSelectionState);
}

__forceinline SceneSelectionView *Selection()
{
    return reinterpret_cast<SceneSelectionView *>(g_SecondaryGameplaySelectionEC8);
}

__forceinline SceneStatisticsGroup &Statistics()
{
    SceneStatisticsGroup *groups = reinterpret_cast<SceneStatisticsGroup *>(g_SecondaryGameplayStatistics);
    return groups[static_cast<unsigned int>(State().character) * 3 + State().shot];
}

__forceinline ChainElement *RegisterGameSceneChain(GameSceneView *self,
    ChainCallback callback, int priority, bool draw)
{
    GameSceneChain *element = new GameSceneChain;
    element->SetCallback(callback);
    element->context = self;
    element->flags = (element->flags & ~2u) | 1;
    if (draw) AddToDrawChain(element, priority);
    else AddToUpdateChain(element, priority);
    return element;
}

typedef char GameSceneSettingsOffset[(offsetof(GameSceneView, settings) == 0x24) ? 1 : -1];
typedef char GameSceneStateSize[(sizeof(GameSceneState) == 0x90) ? 1 : -1];
typedef char SceneStatisticsGroupSize[(sizeof(SceneStatisticsGroup) == 0x68d4) ? 1 : -1];
}

// 0x41F7D0 and0x41F7E0: return the stored value in ST0.
inline double __stdcall SetRuntimeGameSceneElapsed(double value)
{
    return reinterpret_cast<SceneTimingView *>(g_PauseRecordTiming)->elapsed = value;
}

inline double __stdcall SetRuntimeGameSceneLimit(double value)
{
    return reinterpret_cast<SceneTimingView *>(g_PauseRecordTiming)->limit = value;
}

// 0x41F8F0: build or restore the gameplay scene from the current selection.
int __cdecl InitializeRuntimeGameScene()
{
    GameSceneView *self = reinterpret_cast<GameSceneView *>(g_Game);
    SceneRuntimeView &runtime = *reinterpret_cast<SceneRuntimeView *>(&g_MainRuntime);
    void *created;
    self->flags |= 4;
    while (*reinterpret_cast<const int *>(g_RenderBatch) >= 0)
    {
        if (g_MainRuntime.flags & 0x180) goto failed;
        Sleep(1);
    }
    if (!g_ReplayModeFlags) Sleep(60);
    runtime.loadingVm->event = 2;
    ExecuteAnimationVm(runtime.loadingVm);
    g_AnimationTimeScale = 1.0f;
    State().frame0 = 0;
    State().frame1 = 0;

    if (g_ReplayModeFlags)
    {
        if (State().stage == 7) State().difficulty = 4;
        SceneStatisticsRecord *record = &Statistics().records[State().difficulty];
        State().highScore = record->highScore;
        State().stageLives = record->lives;
        if (!(State().flags & 8)) State().shotType = 0;
        State().maximumPlayerValue = static_cast<int>(
            static_cast<unsigned int>(g_RuntimeMaximumPlayerValues[State().difficulty]) * 100u);
        const int initialPlayerValue = static_cast<int>(
            static_cast<unsigned int>(g_RuntimeInitialPlayerValues[State().difficulty]) * 100u);
        const int roundedPlayerValue = initialPlayerValue / 100 * 100;
        State().collisions = 0;
        State().score = 0;
        State().initialPlayerValue = initialPlayerValue;
        State().playerValue = roundedPlayerValue;
        State().fragments = 0;
        if (!(State().flags & 0x10)) State().lives = 2;
        else if (!State().initialLives) State().lives = 9;
        else State().lives = State().initialLives - 1;
        if (!CreateSecondaryPlayerController()) goto failed;

        if (static_cast<int>(State().stage) > 1 && State().stage != 7)
            State().power = State().maximumPower;
        else
        {
            State().power = 0;
            if (State().maximumPower < 0) State().power = State().maximumPower;
        }
        ResetSecondaryPlayerEmitters(
            reinterpret_cast<SecondaryDamageReferencesView *>(g_SecondaryActorReferences));
        State().flags &= ~4u;
        if (!self->mode && Statistics().played < 99999) ++Statistics().played;
        State().extraScore = 0;
        State().lifeValue = (static_cast<unsigned char>(State().flags) & 8) ? -512 : 0;
    }
    else if (State().score > State().highScore)
        State().highScore = State().score;

    State().gaugeValue = 0;
    State().gaugeTime.SetFrame(-1);
    self->update = RegisterGameSceneChain(self,
        reinterpret_cast<ChainCallback>(SecondaryGameplayUpdateCallback), 10, false);
    self->draw = RegisterGameSceneChain(self,
        reinterpret_cast<ChainCallback>(RuntimeGameDrawCallback), 55, true);
    memcpy(&self->settings, &runtime.settings, sizeof(self->settings));
    self->stageId = Selection()->stageId;

    if (!(State().flags & 2))
    {
        if (!CreateReplayRecording(self->mode)) goto failed;
        if (!CreateStageResource(Selection()->stageFile)) goto failed;
        if (!CreateSecondaryDebugHud()) goto failed;
        if (!CreateBulletManager()) goto failed;
        if (!CreateItemManager()) goto failed;
        if (!CreateLaserManager()) goto failed;
        if (!CreatePauseSession()) goto failed;
        if (!CreateHintManager()) goto failed;
        created = CreateReplayFileBrowser();
    }
    else
    {
        RestoreRuntimeReplaySceneState();
        InitializeSecondaryDebugHudVisuals(reinterpret_cast<SecondaryDebugHudOwned *>(g_SecondaryActorHud));
        created = CreateStageResource(Selection()->stageFile);
    }
    if (!created) goto failed;
    if (!(State().flags & 9))
    {
        if (!CreateSecondaryMaster(Selection()->actorFile)) goto failed;
    }
    else ResetRuntimeGameMasterState();
    if (!CreateSecondaryAuxiliaryOwner()) goto failed;
    if (!CreateStageAuxiliary()) goto failed;
    if (!CreateSecondarySpellStage()) goto failed;

    if (!(State().flags & 0x20))
    {
        ResetSecondaryGameplayAudio();
        QueueMusicWaveRequest(0, Selection()->music[0]);
        QueueMusicWaveRequest(1, Selection()->music[1]);
    }
    SetRuntimeGameSceneLimit(0.0);
    SetRuntimeGameSceneElapsed(0.0);
    SetStageTimer(&self->time, 0);
    while (g_SoundManagerQueue.commands[0].opcode) Sleep(16);
    if (State().selection) State().frame1 = 0;
    State().selection = 0;
    DismissRuntimePrompt(&g_MainRuntime);
    self->flags &= ~4u;
    State().flags &= ~0x0bu;
    FrameRuntime().worker.pending = 0;
    FrameRuntime().worker.stopRequested = 1;
    g_TitleMenuInitializationState = 0;
    g_RuntimePrimaryPostDraw = 0;
    g_RuntimeSecondaryPostDraw = 0;
    PauseSecondaryGameplayObject(self);
    return 0;

failed:
    self->flags |= 8;
    CompleteRuntimePrompt(&g_MainRuntime);
    FrameRuntime().worker.pending = 0;
    FrameRuntime().worker.stopRequested = 1;
    if (self->update) self->update->flags |= 2;
    if (self->draw) self->draw->flags |= 2;
    return -1;
}
