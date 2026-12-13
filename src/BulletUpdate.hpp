#pragma once
#include "Bullet.hpp"
#include "AnimationVm.hpp"

struct BulletUpdateRecordView
{
    unsigned int flags;
    int countdown004;
    AnimationVmView animation;
    CameraVector position, velocity;
    float speed, angle, width, height;
    StageTimerView clearTime, timer478;
    unsigned char unknown48c[0x4a0 - 0x48c];
    int outsideGrace, clearScript;
    unsigned int patternFlags;
    unsigned char unknown4ac[0x4b2 - 0x4ac];
    unsigned short state;
    unsigned char unknown4b4[4];
    BulletUpdateRecordView *nextDraw;
    unsigned char unknown4bc[0x4cc - 0x4bc];
    int drawLayer;
    unsigned char unknown4d0[0x680 - 0x4d0];
    BulletPatternRecord patterns[11];
    unsigned char unknown8bc[0x910 - 0x8bc];
};

struct BulletUpdateManagerView
{
    unsigned char unknown000[0x14];
    BulletUpdateRecordView *heads[6], *tails[6];
    unsigned char unknown044[0x5c - 0x44];
    int activeCount;
    unsigned int unknown060;
    BulletUpdateRecordView records[0x7d1];

    int Update();
};

void __stdcall ResetBulletRecord(BulletUpdateRecordView *self);
int __stdcall UpdateBulletRecord(BulletUpdateRecordView *self);

// Separate native pattern owners. Their implementations are reconstructed
// independently; these declarations do not claim their original class ABI.
void __fastcall ExecuteBulletPatternCommands(BulletUpdateRecordView *self);
int __stdcall UpdateBulletInitialSpeed(BulletUpdateRecordView *self);
int __stdcall UpdateBulletAcceleration(BulletUpdateRecordView *self);
int __stdcall UpdateBulletAngularAcceleration(BulletUpdateRecordView *self);
int __stdcall UpdateBulletRepeatedRelativeTurn(BulletUpdateRecordView *self);
int __stdcall UpdateBulletRepeatedAbsoluteTurn(BulletUpdateRecordView *self);
int __stdcall UpdateBulletRepeatedAimTurn(BulletUpdateRecordView *self);
void __stdcall UpdateBulletWallBounce(BulletUpdateRecordView *self);
int __stdcall UpdateBulletHomingTurn(BulletUpdateRecordView *self);
int __stdcall UpdateBulletVelocityTween(BulletUpdateRecordView *self);
void __stdcall UpdateBulletPositionDrift(BulletUpdateRecordView *self);
void __stdcall WrapBulletHorizontal(BulletUpdateRecordView *self);
void __stdcall WrapBulletVertical(BulletUpdateRecordView *self);

typedef char BulletUpdateRecordSize[(sizeof(BulletUpdateRecordView) == 0x910) ? 1 : -1];
typedef char BulletUpdateVm[(offsetof(BulletUpdateRecordView, animation) == 8) ? 1 : -1];
typedef char BulletUpdatePosition[(offsetof(BulletUpdateRecordView, position) == 0x43c) ? 1 : -1];
typedef char BulletUpdateWidth[(offsetof(BulletUpdateRecordView, width) == 0x45c) ? 1 : -1];
typedef char BulletUpdateTime[(offsetof(BulletUpdateRecordView, clearTime) == 0x464) ? 1 : -1];
typedef char BulletUpdateFlags[(offsetof(BulletUpdateRecordView, patternFlags) == 0x4a8) ? 1 : -1];
typedef char BulletUpdateState[(offsetof(BulletUpdateRecordView, state) == 0x4b2) ? 1 : -1];
typedef char BulletUpdateNext[(offsetof(BulletUpdateRecordView, nextDraw) == 0x4b8) ? 1 : -1];
typedef char BulletUpdateLayer[(offsetof(BulletUpdateRecordView, drawLayer) == 0x4cc) ? 1 : -1];
typedef char BulletUpdatePatterns[(offsetof(BulletUpdateRecordView, patterns) == 0x680) ? 1 : -1];
typedef char BulletUpdatePool[(offsetof(BulletUpdateManagerView, records) == 0x64) ? 1 : -1];
