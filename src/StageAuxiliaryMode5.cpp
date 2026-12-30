#include "StageAuxiliary.hpp"
#include "StageMesh.hpp"
#include "MeshEffects.hpp"
#include "SecondaryPlayerController.hpp"
#include "SecondaryActorRuntime.hpp"
#include "SecondaryDamage.hpp"
#include "RuntimeGameRewards.hpp"

// Original source identity is open; these are the already maintained global
// pointer types for the secondary player and stage-effect event owner.
extern SecondaryPlayerControllerView *g_SecondaryPlayerControllerInstance;
struct MeshEffectEventView;
extern MeshEffectEventView *g_MeshEffectEvent;

void __stdcall EndSecondarySpecialState(int value);
void __stdcall ResetSecondaryPlayerEmitters(SecondaryDamageReferencesView *self);
int __stdcall UpdateStageAuxiliaryMode5Effect(StageAuxiliaryView *self);

struct StageAuxiliaryEventCounterView
{
    unsigned char unknown000[0x14];
    int count;
};

typedef char StageAuxiliaryPlayerModeOffset[
    (offsetof(SecondaryPlayerControllerView, mode) == 0x928) ? 1 : -1];
typedef char StageAuxiliaryPlayerFlagsOffset[
    (offsetof(SecondaryPlayerControllerView, flags) == 0x8bc4) ? 1 : -1];

namespace
{
// No clamp: the native OR-and-shift sequence propagates non-byte bits from
// malformed frame values. Signed division is truncation toward zero.
static __forceinline unsigned int RepeatGrayWithOpaqueAlpha(int shade)
{
    const unsigned int value = static_cast<unsigned int>(shade);
    return (((value | 0xffffff00u) << 8 | value) << 8) | value;
}
}

// The complete 636-byte owner at 0x407720 performs the spell's screen tint,
// VM/player synchronization, finite-duration damage region and final cleanup.
int __stdcall UpdateSecondarySpecialMode5(StageAuxiliaryView *self)
{
    unsigned int *id = &self->animationId040;
    AnimationVmView *vm = FindAnimationVmById(g_RenderBatch, AnimationVmId(*id));
    if (!vm)
        *id = 0;

    if (self->timer028.current > 1)
    {
        int numerator = static_cast<int>(
            static_cast<unsigned int>(self->timer028.current) * 96u);
        int shade = numerator / 30 + 32;
        // Capture the live stage root before packing the three gray components.
        StageResourceView *stage = static_cast<StageResourceView * volatile &>(g_StagePrimary);
        stage->tint = RepeatGrayWithOpaqueAlpha(shade);
    }
    else if (self->timer014.current >= 890)
    {
        int numerator = static_cast<int>(
            (static_cast<unsigned int>(self->timer014.current) * 3u -
             2670u) * 32u);
        g_StagePrimary->tint = RepeatGrayWithOpaqueAlpha(numerator / 30 + 32);
    }
    else if (self->timer014.current < 30)
    {
        int numerator = static_cast<int>(
            static_cast<unsigned int>(self->timer014.current) * 96u);
        g_StagePrimary->tint = RepeatGrayWithOpaqueAlpha(128 - numerator / 30);
    }
    else
        g_StagePrimary->tint = 0xff202020;

    if (!vm)
    {
        SecondaryPlayerControllerView *player = g_SecondaryPlayerControllerInstance;
        player->flags &= ~4u;
        QueueSecondaryActorSound(0x33, player->position.x);
        AddRuntimeGamePower(10);
        ResetSecondaryPlayerEmitters(
            reinterpret_cast<SecondaryDamageReferencesView *>(g_SecondaryPlayerControllerInstance));
        return -1;
    }

    SecondaryPlayerControllerView *player = g_SecondaryPlayerControllerInstance;
    self->origin = player->position;
    PositionSecondaryAnimationVm(vm, &player->position);

    if (!(player->flags & 4) || player->mode == 4 || player->mode == 2)
    {
        UpdateMeshEffectSpellState();
        ++reinterpret_cast<StageAuxiliaryEventCounterView *>(g_MeshEffectEvent)->count;
        player->mode = 1;
        if (self->timer028.current == 0)
        {
            StageTimerView &timer = self->timer028;
            if (!(timer.flags & 1))
            {
                timer.fraction = 0.0f;
                timer.current = 0;
                timer.previous = -999999;
                timer.scale = &g_AnimationTimeScale;
                timer.flags |= 1;
            }
            timer.fraction = 1.0f;
            timer.current = 1;
            timer.previous = 0;
            g_SoundManagerQueue.QueueEffect(0x26);
            AllocateSecondaryDamageRegion(
                reinterpret_cast<SecondaryDamageReferencesView *>(player),
                &self->origin, 32.0f, 20.0f, 30, 75);
        }
    }

    if (self->timer028.current > 0)
    {
        player->flags &= ~4u;
        SignalSecondaryAnimation(id);
        UpdateStageAuxiliaryMode5Effect(self);
        self->radius = static_cast<float>(self->radiusStep + self->radius);
        AdvanceStageTimer(&self->timer028);
        EndSecondarySpecialState(40);
        if (self->timer028.current > 30)
        {
            g_SecondaryPlayerControllerInstance->flags &= ~4u;
            ReleaseSecondaryAnimation(reinterpret_cast<const AnimationVmId &>(*id));
            *id = 0;
            return -1;
        }
    }
    return 0;
}
