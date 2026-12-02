// The CRT allocator release does not throw C++ exceptions.
extern "C" __declspec(nothrow) void __cdecl free(void *);
#include "RuntimeGameLifetime.hpp"
#include "MainRuntime.hpp"
#include "AsciiLifecycle.hpp"
#include "AnimationVmFactory.hpp"
#include "StageAuxiliary.hpp"
#include "Bullet.hpp"
#include "Item.hpp"
#include "Laser.hpp"
#include "Hint.hpp"
#include "PauseContinueMenu.hpp"
#include "SecondaryDebugHudLifetime.hpp"
#include "SecondaryPlayerStorageLifecycle.hpp"
#include "SecondaryActorRuntime.hpp"
#include "SecondaryAuxiliaryOwner.hpp"
#include "SecondarySpellStageOwned.hpp"
#include "SecondaryReplayState.hpp"
#include "SmollScoreStorage.hpp"
#include "SoundQueue.hpp"
#include <new>
#include <string.h>

int __cdecl SaveSecondaryGameplayStatisticsFile();
void __stdcall StartMenuTransitionOverlay(float x, float y);
void __stdcall DestroyRuntimeHintManager(HintInf *self);
void __stdcall DestroySecondaryMaster(SecondaryMasterView *self);
void __stdcall PrepareSecondaryMasterDestruction(SecondaryMasterView *self);
AnimationVmId __stdcall CreateDirectPositionAnimationVmId(AnimationFileView *file,
    const CameraVector *position, int script, int layer);

extern int g_MenuPreviousVariant;
extern unsigned int g_ReplayStageBonus;
extern int g_TitleMenuInitializationState;
extern SecondaryPlayerControllerView *g_SecondaryPlayerControllerInstance;
extern void (__cdecl *g_RuntimePrimaryPostDraw)();
extern void (__cdecl *g_RuntimeSecondaryPostDraw)();

namespace
{
struct GameChains
{
    unsigned int unknown000[2];
    ChainElement *update, *draw;
};

struct RuntimeGameCleanupView
{
    unsigned char unknown000[0x200];
    unsigned int options;
    unsigned char unknown204[0x558 - 0x204];
    int nextScene;
    unsigned char unknown55c[0x9c0 - 0x55c];
    unsigned int clearColor;
};

inline RuntimeGameCleanupView &Runtime()
{
    return *reinterpret_cast<RuntimeGameCleanupView *>(&g_MainRuntime);
}

__forceinline void RemoveGameChain(ChainElement *element)
{
    ChainManagerView *manager = g_ChainManager;
    if (element)
    {
        if (g_MainRuntime.flags & 0x8000)
        {
            EnterCriticalSection(&g_MainRuntime.criticalSections[0]);
            ++g_MainRuntime.criticalDepth[0];
        }
        UnregisterChainElement(manager, element);
        if (g_MainRuntime.flags & 0x8000)
        {
            LeaveCriticalSection(&g_MainRuntime.criticalSections[0]);
            --g_MainRuntime.criticalDepth[0];
        }
    }
}
}

// 0x41FE10: preserve or destroy scene owners according to the next transition.
void __stdcall DestroyRuntimeGameScene(GameInf *self)
{
    SaveSecondaryGameplayStatisticsFile();
    g_AnimationTimeScale = 1.0f;
    g_StageResourceFlags &= ~3u;
    g_RuntimePrimaryPostDraw = 0;
    g_RuntimeSecondaryPostDraw = 0;
    int scene = Runtime().nextScene;
    if (scene == 10 || scene == 11) goto AsciiTransition;
    if (scene == 12) goto ReuseTransition;
    if (scene == 4) goto PlainTransition;
    if (scene == 16) goto PlainTransition;
    if (scene == 14) goto BonusTransition;
    goto CleanupOwners;

AsciiTransition:
    {
        unsigned int &transition = g_AsciiManager->unknown184b4;
        CameraVector position = {480.0f, 392.0f, 0.0f};
        if (!transition)
            transition = CreateDirectPositionAnimationVmId(
                reinterpret_cast<AnimationFileView *>(g_AsciiManager->animation), &position, 16, 22).value;
        if (g_MenuPreviousVariant == g_StageVariant) g_StageResourceFlags |= 1;
    }
    goto CleanupOwners;

ReuseTransition:
    {
        StartMenuTransitionOverlay(480.0f, 392.0f);
        g_StageResourceFlags |= 2;
    }
    goto CleanupOwners;

PlainTransition:
    StartMenuTransitionOverlay(480.0f, 392.0f);
    goto CleanupOwners;
BonusTransition:
    {
        StartMenuTransitionOverlay(480.0f, 392.0f);
        if (g_MenuPreviousVariant != g_StageVariant)
        {
            ++g_ReplayStageBonus;
            if (static_cast<int>(g_ReplayStageBonus) >= 10) g_ReplayStageBonus = 9;
            g_StageResourceFlags |= 8;
        }
        g_StageResourceFlags |= 1;
    }

CleanupOwners:
    if (!(g_StageResourceFlags & 2))
    {
        if (Runtime().nextScene != 15 && Runtime().nextScene != 16)
        {
            TitleMenuRecordView *owner = reinterpret_cast<TitleMenuRecordView *>(g_SecondaryReplayCurrent);
            if (owner)
            {
                owner->~TitleMenuRecordView();
                ::operator delete(owner);
            }
        }
        {
            StageResourceView *owner = g_StagePrimary;
            if (owner)
            {
                owner->~StageResourceView();
                ::operator delete(owner);
            }
        }
        {
            StageResourceView *owner = g_StageSecondary;
            if (owner)
            {
                owner->~StageResourceView();
                ::operator delete(owner);
            }
        }
        {
            PauseContinueMenuView *owner = g_SecondaryPauseSession;
            if (owner)
            {
                owner->~PauseContinueMenuView();
                ::operator delete(owner);
            }
        }
        {
            SecondaryDebugHudOwned *owner = reinterpret_cast<SecondaryDebugHudOwned *>(g_SecondaryActorHud);
            if (owner)
            {
                owner->~SecondaryDebugHudOwned();
                ::operator delete(owner);
            }
        }
        SecondaryPlayerControllerView *player = g_SecondaryPlayerControllerInstance;
        if (player)
        {
            reinterpret_cast<SecondaryPlayerVmOwner *>(player)->~SecondaryPlayerVmOwner();
            ::operator delete(player);
        }
        {
            BulletInf *owner = g_BulletManager;
            if (owner)
            {
                owner->~BulletInf();
                ::operator delete(owner);
            }
        }
        {
            ItemInf *owner = g_ItemManager;
            if (owner)
            {
                owner->~ItemInf();
                ::operator delete(owner);
            }
        }
        {
            LaserInf *owner = g_LaserManager;
            if (owner)
            {
                owner->~LaserInf();
                ::operator delete(owner);
            }
        }
        HintInf *hint = g_HintManager;
        if (hint)
        {
            DestroyRuntimeHintManager(hint);
            ::operator delete(hint);
        }
        ReplayFileBrowserView *browser = g_ReplayFileBrowser;
        if (browser)
        {
            reinterpret_cast<NumericPopupStorage *>(browser)->~NumericPopupStorage();
            ::operator delete(browser);
        }
    }
    else
    {
        ClearSecondaryDebugHudResources();
        {
            StageResourceView *owner = g_StageSecondary;
            if (owner)
            {
                owner->~StageResourceView();
                ::operator delete(owner);
            }
        }
        g_StageSecondary = g_StagePrimary;
        GameChains *pause = reinterpret_cast<GameChains *>(g_SecondaryPauseSession);
        if (pause->update) pause->update->flags &= ~2u;
        if (pause->draw) pause->draw->flags &= ~2u;
        if (g_BulletManager->updateElement) g_BulletManager->updateElement->flags &= ~2u;
        if (g_BulletManager->drawElement) g_BulletManager->drawElement->flags &= ~2u;
        TitleMenuRecordView *record = reinterpret_cast<TitleMenuRecordView *>(g_SecondaryReplayCurrent);
        if (record->secondaryChain) record->secondaryChain->flags &= ~2u;
        if (record->drawChain) record->drawChain->flags &= ~2u;
        memset(g_ItemManager->items, 0, sizeof(g_ItemManager->items));
    }

    if (!(g_StageResourceFlags & 9))
    {
        SecondaryMasterView *master = g_SecondaryMaster;
        if (master)
        {
            DestroySecondaryMaster(master);
            ::operator delete(master);
        }
    }
    else PrepareSecondaryMasterDestruction(g_SecondaryMaster);
    SecondaryAuxiliaryOwnerView *auxiliary = g_SecondaryAuxiliaryOwner;
    if (auxiliary)
    {
        DestroySecondaryAuxiliaryOwner(auxiliary);
        ::operator delete(auxiliary);
    }
    {
        StageAuxiliaryView *owner = reinterpret_cast<StageAuxiliaryView *>(g_MeshEffectEnemy);
        if (owner)
        {
            owner->~StageAuxiliaryView();
            ::operator delete(owner);
        }
    }
    {
        SecondarySpellStageOwned *owner = reinterpret_cast<SecondarySpellStageOwned *>(g_MeshEffectSpell);
        if (owner)
        {
            owner->~SecondarySpellStageOwned();
            ::operator delete(owner);
        }
    }

    GameChains *chains = reinterpret_cast<GameChains *>(self);
    RemoveGameChain(chains->update);
    RemoveGameChain(chains->draw);
    g_Game = 0;
    if (!(g_StageResourceFlags & 0x22))
    {
        if (Runtime().options & 0x10) EnqueueSoundCommand(&g_SoundManagerQueue, 4, 0, "dummy");
        else EnqueueSoundCommand(&g_SoundManagerQueue, 3, 0, "dummy");
    }
    Runtime().clearColor = static_cast<signed char>(g_StageResourceFlags & 1) ? 0 : 0xff000000;
    g_TitleMenuInitializationState = 1;
}
