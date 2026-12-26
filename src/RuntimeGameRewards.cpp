#include "RuntimeGameRewards.hpp"
#include "AnimationVmFactory.hpp"
#include "AnimationSpriteBinding.hpp"
#include "AsciiLifecycle.hpp"
#include "MeshEffects.hpp"
#include "PauseContinueMenu.hpp"
#include "MenuPartnerSelection.hpp"

namespace
{
struct RewardHudView
{
    unsigned char unknown000[0x4350];
    AnimationVmId digits[8], message, status;
    unsigned char unknown4378[0x43bc - 0x4378];
    AnimationVmId stateVm;
    int state;
    unsigned char unknown43c4[0x444c - 0x43c4];
    AnimationFileView *file;
};

__forceinline AnimationDocumentView *RewardAsciiDocument(const AsciiManagerObject *ascii)
{
    return ascii->animation;
}

__forceinline void ClearRewardAnimation(AnimationVmId *id)
{
    ReleaseSecondaryAnimation(*id);
    id->value = 0;
}

__forceinline void BuildScoreDigits(RewardHudView *self, int value)
{
    int visible = 0;
    int divisor = 10000000;
    for (int i = 0; i < 8; ++i)
    {
        ClearRewardAnimation(&self->digits[i]);
        self->digits[i] = CreateAnimationVmId(
            reinterpret_cast<AnimationFileView *>(RewardAsciiDocument(g_AsciiManager)), i + 5, 22);
        int digit = value / divisor;
        const int remaining = value % divisor;
        if (digit) visible = 1;
        AnimationVmView *vm = FindAnimationVmById(g_RenderBatch, self->digits[i]);
        if (vm)
            BindAnimationSprite(reinterpret_cast<AnimationDocumentView *>(vm->file), digit + 0xf3, vm);
        if (!visible) HideMenuAnimationTree(self->digits[i]);
        else ShowPauseMenuAnimationTree(self->digits[i]);
        value = remaining;
        divisor /= 10;
    }
}
}

// 0x41F010: display a reward notification and, for kind zero, its score digits.
void __stdcall ShowRuntimeGameReward(SecondaryActorHudView *hud, int kind, int value)
{
    RewardHudView *self = reinterpret_cast<RewardHudView *>(hud);
    switch (kind)
    {
    case 0:
    {
        ClearRewardAnimation(&self->message);
        self->message = CreateAnimationVmId(self->file, 0x24, 22);
        BuildScoreDigits(self, value);
        self->state = 1;
        self->stateVm = CreateAnimationVmId(self->file, 0x47, 22);
        break;
    }
    case 1:
        ClearRewardAnimation(&self->message);
        self->message = CreateAnimationVmId(self->file, 0x25, 22);
        self->state = 1;
        self->stateVm = CreateAnimationVmId(self->file, 0x47, 22);
        break;
    case 2:
        ClearRewardAnimation(&self->status);
        self->status = CreateAnimationVmId(self->file, 0x26, 22);
        break;
    case 3:
        ClearRewardAnimation(&self->status);
        self->status = CreateAnimationVmId(self->file, 0x27, 22);
        break;
    case 4:
        ClearRewardAnimation(&self->status);
        self->status = CreateAnimationVmId(self->file, 0x28, 22);
        break;
    case 5:
        break;
    case 6:
        ClearRewardAnimation(&self->message);
        self->message = CreateAnimationVmId(self->file, 0x29, 22);
        break;
    default:
        // Native dispatches without a range check.
        __assume(0);
    }
}

// 0x420950: cap lives at nine; a successful award plays sound and shows kind4.
void __cdecl AddRuntimeGameLife()
{
    if (++g_SecondaryPlayerLives > 9)
        g_SecondaryPlayerLives = 9;
    else
    {
        g_SoundManagerQueue.QueueEffect(0x2c);
        ShowRuntimeGameReward(g_SecondaryActorHud, 4, 0);
    }
    UpdateSecondaryLivesDisplay(g_SecondaryActorHud, g_SecondaryPlayerLives, g_SecondaryLifeFragments);
}

// 0x4209B0: five fragments award one life; a full life stock clears fragments.
void __cdecl AddRuntimeGameLifeFragment()
{
    if (g_SecondaryPlayerLives >= 9)
    {
        g_SecondaryLifeFragments = 0;
        return;
    }
    if (++g_SecondaryLifeFragments >= 5)
    {
        g_SecondaryLifeFragments = 0;
        AddRuntimeGameLife();
    }
    UpdateSecondaryLivesDisplay(g_SecondaryActorHud, g_SecondaryPlayerLives, g_SecondaryLifeFragments);
}

// 0x420A00: report crossing a power-step boundary after applying the cap.
int __stdcall AddRuntimeGamePower(int amount)
{
    if (g_SecondaryPatternPower >= g_SecondaryPatternMaximumPower) return 0;
    g_SecondaryPatternPower += amount;
    if (g_SecondaryPatternPower > g_SecondaryPatternMaximumPower)
    {
        g_SecondaryPatternPower = g_SecondaryPatternMaximumPower;
        ShowRuntimeGameReward(g_SecondaryActorHud, 2, 0);
    }
    return (g_SecondaryPatternPower - amount) / g_SecondaryPatternPowerUnit !=
        g_SecondaryPatternPower / g_SecondaryPatternPowerUnit;
}
