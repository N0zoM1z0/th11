#pragma once
#include "BulletUpdate.hpp"
#include "SecondaryActorInstructionRecords.hpp"

struct BulletTypeRecord
{
    int script;
    int sprites[48];
    float collisionSize;
    int unknown0c8, clearKind;
};
extern BulletTypeRecord g_BulletTypes[];
extern int g_BulletClearScripts[];

int __fastcall TransformBulletSprite(AnimationVmView *vm, int sprite);
int __stdcall SpawnBulletFromRecord(BulletInf *manager,
    SecondaryHostRecord *record, int column, int row, float aim);

typedef char BulletTypeSize[(sizeof(BulletTypeRecord) == 0xd0) ? 1 : -1];
typedef char BulletTypeCollision[(offsetof(BulletTypeRecord, collisionSize) == 0xc4) ? 1 : -1];
