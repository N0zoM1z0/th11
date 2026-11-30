#include "RuntimeGameStageBonus.hpp"
#include "SecondaryGameplay.hpp"
#include "AnimationVmFactory.hpp"

namespace
{
struct StageBonusHudView
{
    unsigned char unknown000[0x4370];
    unsigned int message;
    unsigned char unknown4374[0x43b4 - 0x4374];
    AnimationVmId banner, label;
    unsigned char unknown43bc[0x4420 - 0x43bc];
    unsigned int flags;
    StageTimerView time;
    unsigned char unknown4438[0x444c - 0x4438];
    AnimationFileView *file;
    int bonus;
};
}

// 0x41F2B0: show the stage-clear bonus and add its score contribution.
void __cdecl BeginRuntimeGameStageBonus()
{
    StageBonusHudView *self = reinterpret_cast<StageBonusHudView *>(g_SecondaryActorHud);
    self->banner = CreateAnimationVmId(self->file, 0x48, 22);
    self->bonus = static_cast<int>((g_StageVariant + g_SecondaryPlayerLives) * 1000000u);
    g_SecondaryActorScore += self->bonus / 10;
    if (g_SecondaryActorScore >= 1000000000) g_SecondaryActorScore = 999999999;
    self->flags |= 0x200;
    self->time.SetFrame(-1);
}

// 0x41F380: signal both retained VMs and restart the stage-clear timer.
void __cdecl EndRuntimeGameStageBonus()
{
    StageBonusHudView *self = reinterpret_cast<StageBonusHudView *>(g_SecondaryActorHud);
    SignalSecondaryAnimation(&self->banner.value);
    SignalSecondaryAnimation(&self->label.value);
    self->flags &= ~0x200u;
    self->time.SetFrame(-1);
}

// 0x41F770
void __cdecl SignalRuntimeGameRewardMessage()
{
    StageBonusHudView *self = reinterpret_cast<StageBonusHudView *>(g_SecondaryActorHud);
    SignalSecondaryAnimation(&self->message);
}

// 0x41F780: the first120 stage-clear frames hold the scene transition.
int __cdecl RuntimeGameStageBonusPending()
{
    StageBonusHudView *self = reinterpret_cast<StageBonusHudView *>(g_SecondaryActorHud);
    if ((self->flags & 0x200) && self->time.current < 120) return 1;
    return 0;
}

// 0x41F7B0 and0x41F860: pause the two independent update/draw owner pairs.
void __cdecl PauseRuntimeGamePrimaryChains()
{
    SecondaryGameplayChainsView *self = g_SecondaryGameplayChainsD74;
    self->update->flags |= 2;
    self->draw->flags |= 2;
}

void __cdecl PauseRuntimeGameSecondaryChains()
{
    SecondaryGameplayChainsView *self = g_SecondaryGameplayChainsEC0;
    self->update->flags |= 2;
    self->draw->flags |= 2;
}
