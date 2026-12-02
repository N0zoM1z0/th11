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
