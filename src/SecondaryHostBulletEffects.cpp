#include <math.h>
#pragma intrinsic(sin, cos)
#include "SecondaryHostBulletEffects.hpp"
#include "BulletCommands.hpp"
#include "SecondaryClearing.hpp"
#include "PerspectiveCamera.hpp"

struct MeshEffectActorView;
extern MeshEffectActorView *g_MeshEffectActor;
void __stdcall QuantizeSecondaryActorPosition(const float *position);

// The host TU has its own observed ECX/two-float polar helper at 0x4197B0.
struct SecondaryHostBulletPolarVector
{
    float x, y;
    void SetPolar(float angle, float magnitude);
};

namespace
{
struct BulletFieldParameters
{
    int movePlayer;
    unsigned char unknown004[0x0c];
    float diameter;
    unsigned char unknown014[8];
    float speed;
};

inline CameraVector &ScaleInPlace(CameraVector &vector, float scale)
{
    vector.x = scale * vector.x;
    vector.y *= scale;
    vector.z = scale * vector.z;
    return vector;
}

inline CameraVector *AddVector(CameraVector *output, const CameraVector &left, const CameraVector &right)
{
    output->x = left.x + right.x;
    output->y = left.y + right.y;
    output->z = right.z + left.z;
    return output;
}

inline CameraVector Difference(const CameraVector &left, const CameraVector &right)
{
    CameraVector result = {left.x - right.x, left.y - right.y, left.z - right.z};
    return result;
}

typedef char FieldParameterDiameter[(offsetof(BulletFieldParameters, diameter) == 0x10) ? 1 : -1];
typedef char FieldParameterSpeed[(offsetof(BulletFieldParameters, speed) == 0x1c) ? 1 : -1];
}

// Native 0x418290..0x418451: registered host callback, complete 450-byte body.
int __fastcall UpdateSecondaryBulletReversalField(SecondaryActorStateView *self)
{
    BulletFieldParameters &field =
        *reinterpret_cast<BulletFieldParameters *>(self->unknown124);
    CameraVector difference;
    if (field.movePlayer == 1)
    {
        CameraVector player = reinterpret_cast<SecondaryActorReferencesView *>(
            g_MeshEffectActor)->position;
        difference = Difference(self->world.position, player);
        CameraVector direction = difference;
        direction.z = 0.0f;
        float speed = field.speed;
        D3DXVec3Normalize(&direction, &direction);
        ScaleInPlace(direction, speed);
        AddVector(&player, direction, player);
        QuantizeSecondaryActorPosition(&player.x);
    }

    BulletUpdateRecordView *bullet =
        reinterpret_cast<BulletUpdateRecordView *>(g_BulletManager->bullets);
    for (int remaining = 2000; remaining; ++bullet, --remaining)
    {
        if (!(bullet->flags & 1) || bullet->state != 1) continue;
        short type = *reinterpret_cast<short *>(bullet->unknown8bc + 0x50);
        if (g_BulletTypes[type].script != 0x22) continue;
        float negativeSpeed = -field.speed;
        bullet->speed = negativeSpeed;
        reinterpret_cast<SecondaryHostBulletPolarVector *>(&bullet->velocity)->SetPolar(bullet->angle, negativeSpeed);
        difference.x = self->world.position.x - bullet->position.x;
        difference.y = self->world.position.y - bullet->position.y;
        float distance = difference.x * difference.x + difference.y * difference.y;
        if (distance < field.diameter * field.diameter * 0.25)
            ClearSceneProjectile(reinterpret_cast<SceneClearProjectileView *>(bullet));
    }
    return 0;
}

namespace
{
struct BulletBeamParameters
{
    int subtype, period;
    unsigned char unknown008[8];
    float angle, length;
};

inline float BeamPlayerDistanceSquared(const CameraVector &position)
{
    const CameraVector &player = reinterpret_cast<SecondaryActorReferencesView *>(g_MeshEffectActor)->position;
    float distance = (position.x - player.x) * (position.x - player.x) +
        (position.y - player.y) * (position.y - player.y);
    return distance;
}

inline CameraVector *BeamAdd(CameraVector *output, const CameraVector &left, const CameraVector &right)
{
    output->x = left.x + right.x;
    output->y = left.y + right.y;
    output->z = left.z + right.z;
    return output;
}

inline float BeamCosine(float angle)
{
    float result = static_cast<float>(cos(angle));
    return result;
}

inline float BeamReach(double extent, float angle)
{
    float result = static_cast<float>(extent / BeamCosine(angle));
    return result;
}

inline void SubtractBeam(float &output, const float &left, const float &right)
{
    output = left - right;
}

inline float BeamSine(float angle)
{
    float result = static_cast<float>(sin(angle));
    return result;
}

inline CameraVector BeamSum(const CameraVector &left, const CameraVector &right)
{
    CameraVector result = {left.x + right.x, left.y + right.y, left.z + right.z};
    return result;
}
}

int __fastcall UpdateSecondaryBulletBeamField(SecondaryActorStateView *self)
{
    BulletBeamParameters &field = *reinterpret_cast<BulletBeamParameters *>(self->unknown124);
    CameraVector offset;
    offset.z = 0.0f;
    BulletUpdateRecordView *bullet = reinterpret_cast<BulletUpdateRecordView *>(g_BulletManager->bullets);
    reinterpret_cast<SecondaryHostBulletPolarVector *>(&offset)->SetPolar(field.angle, field.length);
    CameraVector position;
    BeamAdd(&position, self->world.position, offset);
    SecondaryHostInstructions::Record(self, 0)->position = position;
    float length;
    float reflected;
    if (SecondaryHostInstructions::Record(self, 0)->position.x >= 184.0f)
    {
        length = BeamReach(184.0, field.angle);
        reinterpret_cast<SecondaryHostBulletPolarVector *>(&offset)->SetPolar(field.angle, length);
        CameraVector extended;
        BeamAdd(&extended, self->world.position, offset);
        SecondaryHostInstructions::Record(self, 0)->position = extended;
    }
    else if (SecondaryHostInstructions::Record(self, 0)->position.x <= -184.0f)
    {
        reflected = field.angle > 0.0f ?
            static_cast<float>(static_cast<double>(3.1415927f) - field.angle) :
            static_cast<float>(static_cast<double>(3.1415927f) + field.angle);
        length = BeamReach(184.0, reflected);
        reinterpret_cast<SecondaryHostBulletPolarVector *>(&offset)->SetPolar(field.angle, length);
        CameraVector extended;
        BeamAdd(&extended, self->world.position, offset);
        SecondaryHostInstructions::Record(self, 0)->position = extended;
    }
    else if (SecondaryHostInstructions::Record(self, 0)->position.y <= 32.0f)
    {
        reflected = static_cast<float>(field.angle + static_cast<double>(1.5707964f));
        length = BeamReach(192.0, reflected);
        reinterpret_cast<SecondaryHostBulletPolarVector *>(&offset)->SetPolar(field.angle, length);
        CameraVector extended;
        BeamAdd(&extended, self->world.position, offset);
        SecondaryHostInstructions::Record(self, 0)->position = extended;
    }
    else if (432.0 <= SecondaryHostInstructions::Record(self, 0)->position.y)
    {
        reflected = static_cast<float>(field.angle - static_cast<double>(1.5707964f));
        length = BeamReach(208.0, reflected);
        reinterpret_cast<SecondaryHostBulletPolarVector *>(&offset)->SetPolar(field.angle, length);
        CameraVector extended;
        BeamAdd(&extended, self->world.position, offset);
        SecondaryHostInstructions::Record(self, 0)->position = extended;
    }
    int remainder = self->frame.current % field.period;
    if (!remainder ||
        (BeamPlayerDistanceSquared(SecondaryHostInstructions::Record(self, 0)->position) < 576.0f &&
         (remainder == 6 || remainder == 3)))
    {
        SecondaryHostInstructions::ProjectileScale() = *reinterpret_cast<float *>(&self->unknown1590);
        EmitSecondaryHostRecord(SecondaryHostInstructions::Record(self, 0));
        SecondaryHostInstructions::ProjectileScale() = 0.0f;
    }
    for (int remaining = 2000; remaining; ++bullet, --remaining)
    {
        if (!(bullet->flags & 1) || bullet->state != 1) continue;
        short subtype = *reinterpret_cast<short *>(bullet->unknown8bc + 0x52);
        if (subtype != field.subtype) continue;
        CameraVector difference;
        difference.x = self->world.position.x - bullet->position.x;
        SubtractBeam(difference.y, self->world.position.y, bullet->position.y);
        float rotation = static_cast<float>(-(field.angle - static_cast<double>(3.1415927f)));
        float sine = BeamSine(rotation);
        float cosine = BeamCosine(rotation);
        CameraVector rotated;
        rotated.x = difference.x * cosine - sine * difference.y;
        rotated.y = difference.x * sine + difference.y * cosine;
        if (rotated.x > 295.0f || rotated.y > 8.0f ||
            rotated.x < 0.0f || rotated.y < -8.0f) continue;
        ClearSceneProjectile(reinterpret_cast<SceneClearProjectileView *>(bullet));
    }
    return 0;
}

namespace
{
// Slice beginning at bullet+444; its position vector starts eight bytes earlier.
struct RelayBulletZView
{
    float z;
    unsigned char unknown004[0x4b2 - 0x448];
    unsigned short state;
    unsigned char unknown070[0x90c - 0x4b4];
    short type;
};
typedef char RelayZState[(offsetof(RelayBulletZView, state) == 0x6e) ? 1 : -1];
typedef char RelayZType[(offsetof(RelayBulletZView, type) == 0x4c8) ? 1 : -1];

struct BulletRelayHostView
{
    unsigned char unknown000[0x588];
    SecondaryHostRecord record;
    unsigned char unknown79c[0x1590 - 0x79c];
    float projectileScale;
};
typedef char RelayHostRecord[(offsetof(BulletRelayHostView, record) == 0x588) ? 1 : -1];
typedef char RelayHostScale[(offsetof(BulletRelayHostView, projectileScale) == 0x1590) ? 1 : -1];
}

int __fastcall UpdateSecondaryBulletRelayField(SecondaryActorStateView *self)
{
    BulletRelayHostView *view = reinterpret_cast<BulletRelayHostView *>(self);
    BulletUpdateRecordView *bullet = reinterpret_cast<BulletUpdateRecordView *>(g_BulletManager->bullets);
    int period = *reinterpret_cast<int *>(self->unknown124 + 4);
    if (!(self->frame.current % period))
    {
        RelayBulletZView *tail = reinterpret_cast<RelayBulletZView *>(&bullet->position.z);
        for (int remaining = 2000; remaining; ++bullet,
            tail = reinterpret_cast<RelayBulletZView *>(reinterpret_cast<unsigned char *>(tail) + sizeof(BulletUpdateRecordView)), --remaining)
        {
            if (!(bullet->flags & 1) || tail->state != 1) continue;
            short type = tail->type;
            if (g_BulletTypes[type].script != 0xbf) continue;
            CameraVector position = BeamSum(*reinterpret_cast<CameraVector *>(
                reinterpret_cast<unsigned char *>(tail) - offsetof(CameraVector, z)),
                SecondaryHostInstructions::RecordLocal(self, 1));
            view->record.position = position;
            *reinterpret_cast<float *>(reinterpret_cast<unsigned char *>(g_BulletManager) + 0x60) =
                view->projectileScale;
            EmitSecondaryHostRecord(&view->record);
            *reinterpret_cast<float *>(reinterpret_cast<unsigned char *>(g_BulletManager) + 0x60) = 0.0f;
        }
    }
    return 0;
}
