#include "BulletCommands.hpp"
#include "AnimationExecution.hpp"
#include "AnimationVmFactory.hpp"
#include "SecondaryPlayerController.hpp"
#include "SecondaryActorState.hpp"
#include "Random.hpp"
#include "AngleMath.hpp"
#include <string.h>

struct BulletPolarVector
{
    float x, y;
    void SetPolar(float angle, float speed);
};

namespace
{
__forceinline float RandomBetween(const float &high, const float &low)
{
    float range = high - low;
    float unit = static_cast<float>(static_cast<float>(RandomNext32(&g_TextRandomState)) *
        2.3283064365386962890625e-10);
    float delta = unit * range;
    return low + delta;
}
}

int __stdcall SpawnBulletFromRecord(BulletInf *manager,
    SecondaryHostRecord *record, int column, int row, float aim)
{
    BulletUpdateRecordView *first = reinterpret_cast<BulletUpdateRecordView *>(manager->bullets);
    BulletUpdateRecordView *bullet = reinterpret_cast<BulletUpdateRecordView *>(manager->bulletCursor);
    int scanned;
    for (scanned = 0; scanned < 2000; ++scanned)
    {
        if (!bullet->state) break;
        ++bullet;
        if (bullet->state == 5) bullet = first;
    }
    if (scanned >= 2000) return 1;

    float speed;
    float angle = 0.0f;
    if (record->count1 > 1)
        speed = record->speed - (record->speed - record->speed2) * row / record->count1;
    else
        speed = record->speed;
    unsigned short kind = static_cast<unsigned short>(record->kind);
    switch (kind)
    {
    case 0: case 1:
        if (record->count0 & 1)
            angle = static_cast<float>(((column + 1) / 2) * record->angle2 + 0.0f);
        else
            angle = static_cast<float>(record->angle2 * 0.5 + (column / 2) * record->angle2 + 0.0f);
        if (column & 1) angle = static_cast<float>(angle * -1.0);
        if (!kind) angle += aim;
        angle = record->angle + angle;
        break;
    case 2:
        angle = static_cast<float>(aim + 0.0f);
    case 3:
    {
        float ring = static_cast<float>(column * 6.283185482025146484375 / record->count0 + angle);
        angle = record->angle2 * row + record->angle + ring;
        break;
    }
    case 4:
        angle = static_cast<float>(aim + 0.0f);
    case 5:
    {
        float half = static_cast<float>(3.1415927410125732421875 / record->count0 + angle);
        float ring = static_cast<float>(column * 6.283185482025146484375 / record->count0 + half);
        angle = record->angle2 * row + record->angle + ring;
        break;
    }
    case 6:
        angle = RandomBetween(record->angle, record->angle2);
        break;
    case 7:
    {
        speed = RandomBetween(record->speed, record->speed2);
        float ring = static_cast<float>(column * 6.283185482025146484375 / record->count0 + 0.0f);
        angle = record->angle2 * row + record->angle + ring;
        break;
    }
    case 8:
        angle = RandomBetween(record->angle, record->angle2);
        speed = RandomBetween(record->speed, record->speed2);
        break;
    }
    bullet->speed = speed;
    bullet->angle = AddAngles(angle, 0.0f);
    bullet->position = record->position;
    if (record->value20 != 0.0f)
    {
        BulletPolarVector offset;
        offset.SetPolar(bullet->angle, record->value20);
        bullet->position.x += offset.x;
        bullet->position.y = offset.y + bullet->position.y;
    }
    bullet->position.z = 0.1f;
    const float &cutoff = *reinterpret_cast<float *>(reinterpret_cast<unsigned char *>(manager) + 0x60);
    if (cutoff > 0.0f)
    {
        SecondaryPlayerControllerView *player = reinterpret_cast<SecondaryPlayerControllerView *>(g_SecondaryActorReferences);
        float distance =
            (bullet->position.x - player->position.x) * (bullet->position.x - player->position.x) +
            (bullet->position.y - player->position.y) * (bullet->position.y - player->position.y);
        if (cutoff > distance) return -1;
    }
    bullet->flags |= 1;
    bullet->state = 1;
    bullet->clearTime.SetFrame(-1);
    bullet->timer478.SetFrame(-1);
    reinterpret_cast<BulletPolarVector *>(&bullet->velocity)->SetPolar(angle, speed);
    bullet->patternFlags = record->flags;
    *reinterpret_cast<short *>(bullet->unknown8bc + 0x52) = record->subtype;
    *reinterpret_cast<short *>(bullet->unknown8bc + 0x50) = record->type;
    *reinterpret_cast<int *>(bullet->unknown4bc + 4) = 0;
    bullet->flags = (bullet->flags & ~0xcu) | 2;
    ResetAnimationVm(&bullet->animation);
    bullet->animation.spriteTransform = TransformBulletSprite;
    bullet->animation.unknown430 = reinterpret_cast<unsigned int>(bullet);
    BindAnimationFileScript(reinterpret_cast<AnimationFileView *>(manager->document),
        g_BulletTypes[record->type].script, &bullet->animation);
    bullet->flags &= ~0x10u;
    switch (g_BulletTypes[record->type].clearKind)
    {
    case 0: bullet->clearScript = record->subtype * 2 + 2; break;
    case 1: bullet->clearScript = g_BulletClearScripts[record->subtype]; break;
    case 2: bullet->clearScript = -1; bullet->flags |= 0x10; break;
    case 3: bullet->clearScript = 14; break;
    case 4: bullet->clearScript = 4; break;
    }
    bullet->drawLayer = g_BulletTypes[record->type].drawLayer;
    *reinterpret_cast<int *>(bullet->unknown4bc + 8) = record->value208;
    bullet->outsideGrace = 10;
    float size = g_BulletTypes[record->type].collisionSize;
    bullet->width = bullet->height = size;
    if (record->patterns.values[0].value4 == 2)
    {
        bullet->animation.event = static_cast<unsigned short>(static_cast<short>(record->patterns.values[0].value2) + 7);
        bullet->state = 2;
        const CameraVector &velocity = bullet->velocity;
        CameraVector movement = { static_cast<float>(velocity.x * 4.0),
            static_cast<float>(velocity.y * 4.0), static_cast<float>(velocity.z * 4.0) };
        bullet->position.x -= movement.x;
        bullet->position.y -= movement.y;
        bullet->position.z -= movement.z;
    }
    else
        bullet->animation.event = 2;
    memcpy(bullet->unknown4d0, &record->patterns, sizeof(record->patterns));
    *reinterpret_cast<unsigned int *>(bullet->unknown4ac) = record->flags;
    bullet->patternFlags = 0;
    *reinterpret_cast<int *>(bullet->unknown4bc + 12) = *reinterpret_cast<int *>(&record->unknown20c);
    ExecuteBulletPatternCommands(bullet);
    ExecuteAnimationVm(&bullet->animation);
    ++bullet;
    if (bullet->state == 5)
    {
        manager->bulletCursor = reinterpret_cast<BulletData *>(first);
        return 0;
    }
    manager->bulletCursor = reinterpret_cast<BulletData *>(bullet);
    return 0;
}
