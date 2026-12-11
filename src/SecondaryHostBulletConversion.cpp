#include <math.h>
#pragma intrinsic(fabs)
#include "SecondaryHostBulletConversion.hpp"
#include "BulletCommands.hpp"
#include "AnimationVmFactory.hpp"
#include "SecondaryActorRuntime.hpp"
#include "SecondaryWrappedAngle.hpp"

extern AnimationVmView *g_SecondaryBulletFieldVm;

namespace {
inline float ConversionDistanceSquared(const CameraVector &a, const CameraVector &b)
{
    float result = (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y);
    return result;
}
}

namespace
{
inline short &BulletType(BulletUpdateRecordView *bullet)
{ return *reinterpret_cast<short *>(bullet->unknown8bc + 0x50); }

inline short &BulletSubtype(BulletUpdateRecordView *bullet)
{ return *reinterpret_cast<short *>(bullet->unknown8bc + 0x52); }

inline int &ConversionState(BulletUpdateRecordView *bullet)
{ return *reinterpret_cast<int *>(bullet->unknown4bc + 4); }

__forceinline void SelectClearScript(BulletUpdateRecordView *bullet)
{
    switch (g_BulletTypes[BulletType(bullet)].clearKind)
    {
    case 0: bullet->clearScript = BulletSubtype(bullet) * 2 + 2; break;
    case 1: bullet->clearScript = g_BulletClearScripts[BulletSubtype(bullet)]; break;
    case 2: bullet->clearScript = -1; bullet->flags |= 0x10; break;
    case 3: bullet->clearScript = 14; break;
    case 4: bullet->clearScript = 4; break;
    }
}

inline void ResetConversionAnimation(BulletUpdateRecordView *bullet)
{
    ResetAnimationVm(&bullet->animation);
    bullet->animation.spriteTransform = TransformBulletSprite;
    bullet->animation.unknown430 = reinterpret_cast<unsigned int>(bullet);
}

__forceinline void BindConversionAnimation(BulletUpdateRecordView *bullet, int type, float scale)
{
    float rounded = scale;
    bullet->width = bullet->height = rounded;
    BindAnimationFileScript(reinterpret_cast<AnimationFileView *>(g_BulletManager->document),
        g_BulletTypes[type].script, &bullet->animation);
}

__forceinline void FinishConversion(BulletUpdateRecordView *bullet)
{
    SelectClearScript(bullet);
    bullet->animation.event = 2;
}

inline float AngularDistance(float angle, float reference)
{
    double magnitude = fabs(static_cast<double>(SecondaryWrappedAngleDifference(angle, reference)));
    float rounded = static_cast<float>(magnitude);
    return rounded;
}
}

// Complete native owner: 757 code bytes, three alignment bytes and two tables.
int __fastcall UpdateSecondaryBulletRadialConversion(SecondaryActorStateView *self)
{
    BulletUpdateRecordView *bullet = reinterpret_cast<BulletUpdateRecordView *>(g_BulletManager->bullets);
    ExecuteAnimationVm(g_SecondaryBulletFieldVm);
    for (int remaining = 2000; remaining; ++bullet, --remaining)
    {
        if (!(bullet->flags & 1) || bullet->state != 1) continue;
        float distance = ConversionDistanceSquared(bullet->position, self->world.position);
        if (distance >= (self->meshProgress - 32.0) * (self->meshProgress - 32.0))
        {
            if (!ConversionState(bullet)) continue;
            ConversionState(bullet) = 0;
            ResetConversionAnimation(bullet);
            short subtype = BulletSubtype(bullet);
            BulletType(bullet) = 1;
            BulletSubtype(bullet) = subtype == 1 ? 6 : subtype == 3 ? 13 : 2;
            float size = g_BulletTypes[1].collisionSize;
            bullet->flags &= ~0x10u;
            BindConversionAnimation(bullet, 1, size);
            FinishConversion(bullet);
        }
        else
        {
            if (ConversionState(bullet)) continue;
            QueueSecondaryActorSound(0x18, bullet->position.x);
            ConversionState(bullet) = 1;
            ResetConversionAnimation(bullet);
            short subtype = BulletSubtype(bullet);
            BulletType(bullet) = 0x1c;
            BulletSubtype(bullet) = subtype == 6 ? 1 : subtype == 13 ? 3 : 0;
            BindConversionAnimation(bullet, 0x1c,
                static_cast<float>(g_BulletTypes[0x1c].collisionSize * static_cast<double>(1.2f)));
            bullet->flags &= ~0x10u;
            FinishConversion(bullet);
        }
    }
    return 0;
}

// Complete native owner: 1139 code bytes, one alignment byte and four tables.
int __fastcall UpdateSecondaryBulletAngularConversion(SecondaryActorStateView *self)
{
    // Both branches use the same float workspace for distance and collision size.
    float conversionValue;
    BulletUpdateRecordView *bullet = reinterpret_cast<BulletUpdateRecordView *>(g_BulletManager->bullets);
    ExecuteAnimationVm(g_SecondaryBulletFieldVm);
    for (int remaining = 2000; remaining; ++bullet, --remaining)
    {
        if (!(bullet->flags & 1) || bullet->state != 1) continue;
        unsigned short subtype = BulletSubtype(bullet);
        unsigned int type = subtype == 6;
        BulletType(bullet) = static_cast<short>(type);
        float *parameters = reinterpret_cast<float *>(self->unknown124);
        if (!static_cast<short>(type) &&
            (type = subtype == 1, BulletType(bullet) = static_cast<short>(type), !static_cast<short>(type)))
        {
            conversionValue = AngularDistance(bullet->angle, parameters[5]);
            if (conversionValue > parameters[6])
            {
                if (!ConversionState(bullet)) continue;
                ConversionState(bullet) = 0;
                ResetConversionAnimation(bullet);
                BulletType(bullet) = 1;
                BulletSubtype(bullet) = 2;
                conversionValue = g_BulletTypes[1].collisionSize;
                bullet->flags &= ~0x10u;
                BindConversionAnimation(bullet, 1, conversionValue);
                FinishConversion(bullet);
            }
            else
            {
                if (ConversionState(bullet)) continue;
                QueueSecondaryActorSound(0x18, bullet->position.x);
                ConversionState(bullet) = 1;
                ResetConversionAnimation(bullet);
                BulletType(bullet) = 0x1c;
                BulletSubtype(bullet) = 0;
                conversionValue = static_cast<float>(
                    g_BulletTypes[0x1c].collisionSize * static_cast<double>(1.6f));
                BindConversionAnimation(bullet, 0x1c, conversionValue);
                bullet->flags &= ~0x10u;
                FinishConversion(bullet);
            }
        }
        else
        {
            conversionValue = AngularDistance(bullet->angle, parameters[4]);
            if (conversionValue > parameters[6])
            {
                if (!ConversionState(bullet)) continue;
                ConversionState(bullet) = 0;
                ResetConversionAnimation(bullet);
                BulletType(bullet) = 1;
                BulletSubtype(bullet) = 6;
                conversionValue = g_BulletTypes[1].collisionSize;
                bullet->flags &= ~0x10u;
                BindConversionAnimation(bullet, 1, conversionValue);
                FinishConversion(bullet);
            }
            else
            {
                if (ConversionState(bullet)) continue;
                QueueSecondaryActorSound(0x18, bullet->position.x);
                ConversionState(bullet) = 1;
                ResetConversionAnimation(bullet);
                BulletType(bullet) = 0x1c;
                BulletSubtype(bullet) = 1;
                conversionValue = static_cast<float>(
                    g_BulletTypes[0x1c].collisionSize * static_cast<double>(1.6f));
                BindConversionAnimation(bullet, 0x1c, conversionValue);
                bullet->flags &= ~0x10u;
                FinishConversion(bullet);
            }
        }
    }
    return 0;
}

int __fastcall QueueSecondaryBulletFieldVmEvent3(SecondaryActorStateView *)
{
    g_SecondaryBulletFieldVm->event = 3;
    return 0;
}

int __fastcall ExecuteSecondaryBulletFieldVmEvent2(SecondaryActorStateView *)
{
    // Reload the shared VM slot after publishing the event, as in the native callback.
    AnimationVmView *volatile &vm = g_SecondaryBulletFieldVm;
    vm->event = 2;
    ExecuteAnimationVm(vm);
    return 0;
}
