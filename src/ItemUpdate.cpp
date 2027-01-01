#include "Item.hpp"
#include "SecondaryPlayerDrop.hpp"
#include "SecondaryPlayerWrapItems.hpp"
#include "RuntimeGameRewards.hpp"
#include "RuntimeHudAccessors.hpp"
#include "SecondaryDialogue.hpp"
#include "SmollScoreRuntime.hpp"
#include "InputState.hpp"
#include "ReplayInputRepeat.hpp"

extern InputStateView g_InputState;
int __stdcall AdvanceStageTimer(StageTimerView *self);
void __stdcall AddSecondaryPlayerValue(int amount);

namespace
{
// Round the three products into the state-3 movement vector before adding it.
__forceinline void ScaleAttractionVelocity(CameraVector &movement, const CameraVector &value, const double &scale)
{
    movement.x = static_cast<float>(value.x * scale);
    movement.y = static_cast<float>(value.y * scale);
    movement.z = static_cast<float>(value.z * scale);
}

struct ItemMovementVector
{
    float x, y, z;
    __forceinline ItemMovementVector(float x, float y, float z) : x(x), y(y), z(z) {}
};

__forceinline ItemMovementVector ScaleItemVelocity(const CameraVector &value, float scale)
{
    return ItemMovementVector(value.x * scale, value.y * scale, value.z * scale);
}

__forceinline void AddRoundedMovementComponent(float &position, const float &step)
{
    position = step + position;
}

__forceinline void MoveItem(SecondaryDropRecord *item)
{
    CameraVector &position = item->position;
    const CameraVector &velocity = item->velocity;
    ItemMovementVector movement = ScaleItemVelocity(velocity, g_AnimationTimeScale);
    position.x += movement.x;
    const float &dy = movement.y;
    float &height = position.y;
    AddRoundedMovementComponent(height, dy);
    position.z += movement.z;
}

__forceinline void AddAttractionMovement(CameraVector &position, const CameraVector &movement)
{
    position.x = movement.x + position.x;
    position.y = movement.y + position.y;
    position.z = static_cast<const volatile float &>(position.z) + movement.z;
}

inline float &AttractionSpeed(SecondaryDropRecord *item)
{
    return *reinterpret_cast<float *>(&item->unknown470);
}

inline float ConfiguredAttractionSpeed(SecondaryPlayerControllerView *player)
{
    return reinterpret_cast<SecondaryAttractionConfigurationView *>(player->configuration)->parameter;
}

inline void ChangeItemGauge(int amount)
{
    g_SecondaryControllerGauge = static_cast<int>(
        static_cast<unsigned int>(g_SecondaryControllerGauge) + amount);
    if (g_SecondaryControllerGauge > 1024) g_SecondaryControllerGauge = 1024;
    else if (g_SecondaryControllerGauge < -1024) g_SecondaryControllerGauge = -1024;
}

__forceinline void ExpireTrackedItem(int &state, int &gauge)
{
    state = 0;
    gauge = static_cast<int>(static_cast<unsigned int>(gauge) - 4u);
    if (gauge > 1024) gauge = 1024;
    else if (gauge < -1024) gauge = -1024;
}

inline SecondaryPlayerControllerView *PlayerForTrackedAttraction()
{
    return reinterpret_cast<SecondaryPlayerControllerView *>(g_SecondaryActorReferences);
}

inline SecondaryPlayerControllerView *Player()
{
    SecondaryActorReferencesView *const volatile &references = g_SecondaryActorReferences;
    return reinterpret_cast<SecondaryPlayerControllerView *>(references);
}
}

// Full original owner: code through 0x423EFD, alignment and both jump tables
// through 0x423F3F. Preserve every state, pickup case and early continuation.
int __stdcall UpdateItemManager(ItemInf *self)
{
    SecondaryControllerDropManager *manager = reinterpret_cast<SecondaryControllerDropManager *>(self);
    SecondaryDropRecord *item = manager->records;
    int convertPowerItems = 0;
    manager->historyCount = 0;
    manager->unknown265e64 = 0;
    for (int i = 0; i < 0x896; ++i, ++item)
    {
        if (!item->state)
            continue;
        if (item->state == 5)
        {
            if (--item->group < 0)
            {
                item->state = 2;
                int script = item->kind + 0x60;
                AnimationFileView *file = g_SecondaryActorFiles->file;
                ResetAnimationVm(&item->animation);
                reinterpret_cast<unsigned char *>(&item->animation)[0x41d] = 0x10;
                reinterpret_cast<unsigned char *>(&item->animation)[0x41c] = 0x10;
                BindAnimationScript(file, &item->animation, script);
            }
            continue;
        }

        if (item->state == 1)
        {
            SecondaryPlayerControllerView *player = Player();
            if (!((player->mode == 2 || player->mode == 4 ||
                (item->timer.current < 40 && !(player->position.y < 128.0f)) ||
                (g_SecondaryHostSelectionState.gaugeValue014 < 10000 && !(player->position.y < 128.0f))) &&
                !reinterpret_cast<SecondaryControllerHudView *>(g_SecondaryActorHud)->blocked))
            {
                AttractionSpeed(item) = ConfiguredAttractionSpeed(player);
                item->state = 3;
                goto attract;
            }
            MoveItem(item);
            item->velocity.y = static_cast<float>(item->velocity.y +
                g_AnimationTimeScale * static_cast<double>(0.03f));
            if (item->velocity.y >= 0.0f) item->velocity.x = 0.0f;
            if (item->velocity.y > 2.0f) item->velocity.y = 2.0f;
            if (item->position.y > 472.0)
            {
                item->state = 0;
                continue;
            }
        }
        else if (item->state == 2)
        {
            CameraVector &position = item->position;
            const CameraVector &velocity = item->velocity;
            const float &vx = velocity.x;
            const float &scale = g_AnimationTimeScale;
            const ItemMovementVector motion(vx * scale, velocity.y * scale, velocity.z * scale);
            position.x += motion.x;
            AddRoundedMovementComponent(position.y, motion.y);
            position.z = motion.z + static_cast<const volatile float &>(position.z);
            item->velocity.y = static_cast<float>(item->velocity.y + scale * static_cast<double>(0.03f));
            if (item->velocity.y >= 0.0f)
            {
                const SecondaryPlayerControllerView &player = *PlayerForTrackedAttraction();
                const SecondaryAttractionConfigurationView &configuration =
                    *reinterpret_cast<const SecondaryAttractionConfigurationView *>(player.configuration);
                AttractionSpeed(item) = configuration.parameter;
                item->state = 3;
                goto attract;
            }
            if (item->position.y > 472.0)
            {
                ExpireTrackedItem(item->state, g_SecondaryControllerGauge);
                continue;
            }
        }
        else if (item->state == 3)
        {
attract:
            reinterpret_cast<SecondaryDropPolarVector *>(&item->velocity)->SetPolar(
                AngleToSecondaryPlayer(&item->position), AttractionSpeed(item));
            CameraVector &position = item->position;
            CameraVector movement;
            ScaleAttractionVelocity(movement, item->velocity, g_AnimationTimeScale);
            AddAttractionMovement(position, movement);
            if (AttractionSpeed(item) < 12.0f)
                AttractionSpeed(item) = static_cast<float>(AttractionSpeed(item) + static_cast<double>(0.2f));
            if (Player()->mode == 4)
            {
                item->state = 1;
                item->velocity.x = 0.0f;
                item->velocity.y = 0.0f;
            }
        }
        else if (item->state == 4)
        {
            reinterpret_cast<SecondaryDropPolarVector *>(&item->velocity)->SetPolar(
                AngleToSecondaryPlayer(&item->position), AttractionSpeed(item));
            CameraVector &position = item->position;
            ItemMovementVector movement = ScaleItemVelocity(item->velocity, g_AnimationTimeScale);
            // Read the rounded X step before the old position, as in state 4's native sum.
            position.x = static_cast<const volatile float &>(movement.x) + position.x;
            position.y = movement.y + position.y;
            position.z += movement.z;
            if (AttractionSpeed(item) < 12.0f)
                AttractionSpeed(item) = static_cast<float>(AttractionSpeed(item) + static_cast<double>(0.2f));
            if (Player()->mode == 4)
            {
                item->state = 1;
                item->velocity.x = 0.0f;
                item->velocity.y = 0.0f;
            }
        }

        SecondaryPlayerControllerView *player = Player();
        if (player->mode != 2)
        {
            const CameraVector &position = item->position;
            const CameraVector &lower = player->scaledMinimum;
            const CameraVector &upper = player->scaledMaximum;
            CameraVector minimum = { position.x - 0.0f, item->position.y - 0.0f, position.z - 0.0f };
            CameraVector maximum = { position.x + 0.0f, item->position.y + 0.0f, position.z + 0.0f };
            if (!(lower.x > maximum.x || lower.y > maximum.y ||
                upper.x < minimum.x || upper.y < minimum.y))
            {
                switch (item->kind)
                {
                case 6:
                    if (!AddRuntimeGamePower(g_SecondaryPatternMaximumPower)) goto collected;
                    {
                        ResetSecondaryPlayerEmitters(reinterpret_cast<SecondaryDamageReferencesView *>(Player()));
                        ShowSmallScorePopup(-1, &item->position, 0xffffff40);
                        QueueSecondaryActorSound(0x1d, item->position.x);
                        if (g_SecondaryPatternPower >= g_SecondaryPatternMaximumPower) convertPowerItems = 1;
                        ChangeItemGauge(12);
                    }
                collected:
                    item->state = 0;
                    QueueSecondaryActorSound(0x14, item->position.x);
                    continue;
                case 1:
                case 10:
                    if (!AddRuntimeGamePower(1)) goto collected;
                    {
                        ResetSecondaryPlayerEmitters(reinterpret_cast<SecondaryDamageReferencesView *>(Player()));
                        ShowSmallScorePopup(-1, &item->position, 0xffffff40);
                        QueueSecondaryActorSound(0x1d, item->position.x);
                        if (g_SecondaryPatternPower >= g_SecondaryPatternMaximumPower) convertPowerItems = 1;
                        ChangeItemGauge(12);
                    }
                    break;
                case 2:
                    if (g_SecondaryHostSelectionState.gaugeValue014 < 10000)
                    {
                        int percent = RuntimeHudGaugePercent();
                        int collisions = RuntimeHudCollisionHundreds();
                        int base = SecondaryDialogueClearValue(&g_SecondaryHostSelectionState);
                        int value = (percent + collisions) * base / 100;
                        value = value / 10 * 10;
                        if (value <= 0) value = 10;
                        ShowSmallScorePopup(value, &item->position, 0xffffffff);
                        AddSecondaryActorScore(value);
                    }
                    else
                    {
                        int base = SecondaryDialogueClearValue(&g_SecondaryHostSelectionState);
                        int collisions = RuntimeHudCollisionHundreds();
                        int value = base * (collisions + 100) / 100;
                        value = value / 10 * 10;
                        ShowSmallScorePopup(value, &item->position, 0xffffff00);
                        AddSecondaryActorScore(value);
                    }
                    break;
                case 5:
                    AddRuntimeGameLifeFragment();
                    ChangeItemGauge(256);
                    break;
                case 3:
                {
                    int value = 5000;
                    switch (g_SecondaryActorDifficulty)
                    {
                    case 0: value = 10000; break;
                    case 1: value = 10000; break;
                    case 2: value = 10000; break;
                    case 3: value = 10000; break;
                    case 4: value = 10000; break;
                    }
                    ShowSmallScorePopup(value / 100, &item->position, 0xff00ff00);
                    AddSecondaryPlayerValue(value);
                    break;
                }
                case 8:
                    AddSecondaryPlayerValue(10);
                    AddSecondaryActorScore(10);
                    break;
                case 9:
                    ShowSmallScorePopup(10, &item->position, 0xff00ff00);
                    AddSecondaryPlayerValue(1000);
                    break;
                case 4:
                case 11:
                    if (AddRuntimeGamePower(g_SecondaryPatternPowerUnit))
                    {
                        ResetSecondaryPlayerEmitters(reinterpret_cast<SecondaryDamageReferencesView *>(Player()));
                        QueueSecondaryActorSound(0x1d, item->position.x);
                        ShowSmallScorePopup(-1, &item->position, 0xffffff40);
                        ChangeItemGauge(24);
                        if (g_SecondaryPatternPower >= g_SecondaryPatternMaximumPower) convertPowerItems = 1;
                    }
                    else
                        ShowSmallScorePopup(g_SecondaryPatternPower / 2, &item->position, 0xffff4040);
                    break;
                case 7:
                    AddRuntimeGameLife();
                    ChangeItemGauge(256);
                    break;
                }
                goto collected;
            }

            if (item->state != 4 && item->state != 3)
            {
                const unsigned int keys = reinterpret_cast<const ReplayInputRepeatView *>(&g_InputState)->current;
                if (((keys & 8) && !(player->otherMinimum.x > maximum.x || player->otherMinimum.y > maximum.y ||
                    player->otherMaximum.x < minimum.x || player->otherMaximum.y < minimum.y)) ||
                    (!(keys & 8) && !(player->fullMinimum.x > maximum.x || player->fullMinimum.y > maximum.y ||
                    player->fullMaximum.x < minimum.x || player->fullMaximum.y < minimum.y)))
                {
                    AttractionSpeed(item) = static_cast<float>(ConfiguredAttractionSpeed(player) / 3.0);
                    item->state = 4;
                }
            }
        }
        ExecuteAnimationVm(&item->animation);
        AdvanceStageTimer(&item->timer);
        ++manager->unknown265e64;
    }
    if (convertPowerItems)
        ConvertItemsToDrops(self);
    return 1;
}
