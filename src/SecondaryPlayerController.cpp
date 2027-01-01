#include "SecondaryPlayerController.hpp"
#include "InputBackend.hpp"
#include "ReplayInputRepeat.hpp"
#include "AngleMath.hpp"
#include "SecondaryReplayState.hpp"

namespace
{
__forceinline int Subtract(int a, int b)
{ return static_cast<int>(static_cast<unsigned int>(a) - b); }
__forceinline int Product(int a, int b)
{ return static_cast<int>(static_cast<unsigned int>(a) * b); }
__forceinline SecondaryControllerHudView *Hud()
{ return reinterpret_cast<SecondaryControllerHudView *>(g_SecondaryActorHud); }
__forceinline SecondaryControllerHostView *Host()
{ return reinterpret_cast<SecondaryControllerHostView *>(g_SecondaryProgramHost); }
__forceinline bool SpecialRequested()
{
    const ReplayInputRepeatView &gameplayInput = reinterpret_cast<const ReplayInputRepeatView &>(g_InputState);
    return SecondaryActorEnemy() && !SecondaryActorEnemy()->active &&
        g_SecondaryPatternPower / g_SecondaryPatternPowerUnit != 0 && (gameplayInput.current & 2);
}
__forceinline void Decrement(SecondaryDamageTimerView *time, double frame)
{
    time->previous = time->current;
    double decrement = frame;
    if (!(*time->scale > static_cast<double>(0.99f) && *time->scale < 1.01f))
    {
        // Round the scaled step to single precision before subtracting it.
        const volatile float scaled = static_cast<float>(*time->scale * frame);
        decrement = scaled;
    }
    time->fraction = static_cast<float>(time->fraction - decrement);
    time->current = static_cast<int>(time->fraction);
}
__forceinline void Advance(StageTimerView *time)
{
    time->previous = time->current;
    if (*time->scale > static_cast<double>(0.99f) && *time->scale < 1.01f)
    {
        time->current = static_cast<int>(static_cast<unsigned int>(time->current) + 1);
        time->fraction = static_cast<float>(time->fraction + 1.0);
    }
    else
    {
        time->fraction = *time->scale + time->fraction;
        time->current = static_cast<int>(time->fraction);
    }
}
struct BoundsVector : CameraVector
{
    __forceinline BoundsVector(float x, float y, float z)
    {
        this->x = x;
        this->y = y;
        this->z = z;
    }
};

__forceinline BoundsVector Difference(const CameraVector &a, const CameraVector &b)
{
    return BoundsVector(a.x - b.x, a.y - b.y, a.z - b.z);
}
__forceinline CameraVector Sum(const CameraVector &a, const CameraVector &b)
{
    CameraVector result = { a.x + b.x, a.y + b.y, a.z + b.z };
    return result;
}
__forceinline BoundsVector Half(const CameraVector &a)
{
    return BoundsVector(static_cast<float>(a.x * 0.5),
        static_cast<float>(a.y * 0.5), static_cast<float>(a.z * 0.5));
}
}

int __stdcall UpdateSecondaryPlayerController(SecondaryDamageReferencesView *self)
{
    SecondaryPlayerControllerView *owner = reinterpret_cast<SecondaryPlayerControllerView *>(self);
    switch (owner->mode)
    {
    case 0:
    {
        int &collisions = g_SecondaryCollisionValue;
        collisions = 0;
        const StageTimerView &timer = owner->stateTime;
        owner->y = Subtract(0xf000, Product(timer.current, 0x2800) / 60);
        owner->position.y = static_cast<float>(owner->y * (1.0 / 128.0));
        RefreshSecondaryPlayerEmitters(self);
        owner->fireCount = 0;
        owner->unknown924 = 0;
        if (owner->stateTime.current >= 30)
        {
            ClearSceneProjectiles(1);
            ClearSecondaryObjects(0, 1);
        }
        else
        {
            float radius = static_cast<float>(owner->stateTime.current * 512.0 / 30.0 + 64.0);
            ClearSceneProjectilesInRadius(&owner->savedPosition, radius, 0, 1);
            float innerRadius = static_cast<float>(radius * 0.25);
            ClearSceneProjectilesInRadius(&owner->savedPosition, innerRadius, 0, 0);
            ClearSecondaryObjectsInRadius(&owner->savedPosition, radius, 0, 1);
            ClearSecondaryObjectsInRadius(&owner->savedPosition, innerRadius, 0, 0);
        }
        if (owner->stateTime.current < 60) break;
        owner->mode = 1;
        SetStageTimer(&owner->stateTime, 0);
        // The state0 completion enters state1 in the same frame.
    }
    case 1:
        if (Hud() && !Hud()->blocked && SpecialRequested())
        {
            ActivateSecondaryPlayerSpecial();
            g_SecondaryPatternPower = Subtract(g_SecondaryPatternPower, g_SecondaryPatternPowerUnit);
            ResetSecondaryPlayerEmitters(self);
        }
        if (owner->stateTime.current < 30)
        {
            ClearSceneProjectiles(1);
            ClearSecondaryObjects(0, 1);
        }
        UpdateSecondaryPlayerMovement(self);
        break;
    case 4:
        g_SecondaryCollisionValue = 0;
        if (owner->stateTime.current >= 8)
        {
            BeginSecondaryPlayerDeath(self);
            Host()->deaths = static_cast<int>(static_cast<unsigned int>(Host()->deaths) + 1);
            Host()->deathState = 0;
        }
        else
        {
            if (SpecialRequested())
            {
                SetStageTimer(&owner->stateTime, 60);
                ActivateSecondaryPlayerSpecial();
                g_SecondaryPatternPower = Subtract(g_SecondaryPatternPower, g_SecondaryPatternPowerUnit);
                ResetSecondaryPlayerEmitters(self);
                owner->mode = 1;
            }
            break;
        }
        // State4 after the death transition enters state2 processing immediately.
    case 2:
        g_SecondaryCollisionValue = 0;
        if (owner->stateTime.current == 3)
        {
            int power = g_SecondaryPatternPower;
            g_SecondaryPatternPower = Subtract(g_SecondaryPatternPower, g_SecondaryPatternMaximumPower);
            if (g_SecondaryPatternPower < 0) g_SecondaryPatternPower = 0;
            CameraVector target = { 0.0f, static_cast<float>(owner->position.y - 224.0), 0.0f };
            float angle = SecondaryPlayerAimAngle(self, &target);
            int kinds[7] = { 1, 1, 1, 1, 1, 1, 1 };
            const int lives = g_SecondaryPlayerLives;
            if (lives <= 0)
                kinds[3] = 6;
            else
            {
                // The power tiers share the tail of the kind assignments.
                const int unit = g_SecondaryPatternPowerUnit;
                if (power >= Product(unit, 7))
                {
                    kinds[6] = 4;
                    kinds[5] = 4;
                    kinds[3] = 4;
                }
                else if (power >= Product(unit, 6))
                {
                    kinds[6] = 4;
                    kinds[5] = 4;
                }
                else if (power >= Product(unit, 5))
                {
                    kinds[5] = 4;
                    kinds[3] = 4;
                    goto setDropOne;
                }
                else if (power >= Product(unit, 4))
                {
                    kinds[5] = 4;
                    goto setDropOne;
                }
                else
                {
                    if (power < Product(unit, 3) && lives > 2)
                        goto setOuterDrops;
                    kinds[5] = 4;
                    kinds[3] = 4;
                    kinds[1] = 4;
                    goto spawnDeathDrops;
                }
                kinds[0] = 4;
            setDropOne:
                kinds[1] = 4;
            setOuterDrops:
                kinds[4] = 4;
                kinds[2] = 4;
            }
        spawnDeathDrops:
            for (int i = 0; i < 7; ++i)
                SpawnSecondaryPlayerDrop(g_SecondaryControllerDrops, kinds[i],
                    &owner->position, 0xffffff, static_cast<float>(i * static_cast<double>(3.1415927f) / 28.0 +
                        angle - static_cast<double>(0.3926991f)), 3.0f);
            ResetSecondaryPlayerEmitters(self);
        }
        if (owner->stateTime.current >= 30)
        {
            if (g_SecondaryPlayerLives < 0)
            {
                if (g_SecondaryReplayCurrent->mode == 1) EnterSecondaryContinueMenu();
                else EnterSecondaryGameOverMenu();
            }
            else
            {
                owner->mode = 0;
                g_AnimationTimeScale = 1.0f;
                AllocateSecondaryDamageRegion(self, &owner->position, 32.0f, 16.0f, 30, 150);
                CameraVector position = owner->position;
                owner->position.x = 0.0f;
                owner->savedPosition = position;
                owner->position.y = 480.0f;
                owner->x = 0;
                owner->y = 0xf000;
                SetStageTimer(&owner->statusTime, 280);
                SetStageTimer(&owner->stateTime, 0);
            }
        }
        break;
    case 3:
        if (owner->stateTime.current != 4 && owner->stateTime.current == 15)
        {
            ClearSceneProjectiles(0);
            ClearSecondaryObjects(1, 0);
        }
        break;
    }
    const double frame = 1.0;
    // Keep the radius cursor separate from the motion and timer cursor.
    SecondaryDamageRegionView *volatile radiusRegion = self->regions;
    SecondaryDamageRegionView *region = self->regions;
    for (int i = 0; i < 32; ++i, ++radiusRegion, ++region)
    {
        SecondaryMotionView &motion = region->motion;
        if (!(region->flags & 1)) continue;
        if (!(motion.flags & 1))
        {
            reinterpret_cast<SecondaryVector2 *>(&motion.velocity)->SetPolar(motion.angle, motion.speed);
            motion.velocity.z = 0.0f;
        }
        else
        {
            motion.radius = motion.radialVelocity + motion.radius;
            motion.angle = NormalizeAngle(motion.speed + motion.angle);
        }
        ComposeSecondaryMotion(&motion);
        radiusRegion->radius = region->growth + radiusRegion->radius;
        region->angle = *reinterpret_cast<float *>(&region->unknown00c) + region->angle;
        Decrement(&region->time, frame);
        if (region->time.current <= 0) region->flags &= ~1u;
    }
    bool flash = false;
    if (owner->statusTime.current > 0)
    {
        Decrement(reinterpret_cast<SecondaryDamageTimerView *>(&owner->statusTime), frame);
        if (owner->stateTime.current != owner->stateTime.previous && owner->stateTime.current % 3 == 0)
        {
            owner->animation.flags.value |= 0x8000;
            reinterpret_cast<SecondaryActorAnimationView *>(&owner->animation)->color = 0xff0000ff;
            flash = true;
        }
    }
    if (!flash) owner->animation.flags.value &= ~0x8000u;
    ExecuteAnimationVm(&owner->animation);
    owner->minimum = Difference(owner->position, owner->halfSize);
    owner->maximum = Sum(owner->position, owner->halfSize);
    owner->scaledMinimum = Difference(owner->position, Half(owner->size));
    owner->scaledMaximum = Sum(owner->position, Half(owner->size));
    owner->otherMinimum = Difference(owner->position, owner->otherSize);
    // These two native bounds add the extent first for Y/Z.
    CameraVector otherMaximum = { owner->position.x + owner->otherSize.x,
        owner->otherSize.y + owner->position.y, owner->otherSize.z + owner->position.z };
    owner->otherMaximum = otherMaximum;
    owner->fullMinimum = Difference(owner->position, owner->size);
    CameraVector fullMaximum = { owner->position.x + owner->size.x,
        owner->size.y + owner->position.y, owner->size.z + owner->position.z };
    owner->fullMaximum = fullMaximum;
    Advance(&owner->stateTime);
    Advance(&owner->auxiliaryTime);
    const SecondaryControllerHudView *hud = Hud();
    const SecondaryControllerHostView *host = Host();
    if (!hud->blocked && host && host->enabled && owner->stateTime.current % 60 == 0)
    {
        int &value = g_SecondaryControllerGauge;
        int gauge = static_cast<int>(static_cast<unsigned int>(value) + 1);
        value = gauge;
        if (gauge > 1024) value = 1024;
        else if (gauge < -1024) value = -1024;
    }
    if (!hud->blocked && host && host->enabled && !(hud->flags & 0x10))
    {
        UpdateSecondaryPattern(self);
        UpdateSecondaryProjectiles(self);
        return 1;
    }
    StageTimerView *time = &owner->patternTime;
    if (!(time->flags & 1))
    {
        time->fraction = 0.0f;
        time->current = 0;
        time->previous = -999999;
        time->scale = &g_AnimationTimeScale;
        time->flags |= 1;
    }
    time->current = -1;
    time->fraction = -1.0f;
    time->previous = -2;
    self->tracked = 0;
    self->trackingLocked = 0;
    UpdateSecondaryProjectiles(self);
    return 1;
}
