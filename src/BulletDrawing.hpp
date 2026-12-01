#pragma once
#include "AnimationVm.hpp"
#include <stddef.h>

struct BulletDrawRecordView
{
    // The VM starts at +8. Name only the fields used by this draw walk.
    unsigned char unknown000[0x34];
    float animationAngle;
    unsigned char unknown038[0x3e4 - 0x38];
    CameraVector drawPosition;
    unsigned char unknown3f0[0x40c - 0x3f0];
    unsigned int animationFlags;
    unsigned char unknown410[0x43c - 0x410];
    CameraVector position;
    unsigned char unknown448[0x458 - 0x448];
    float angle;
    unsigned char unknown45c[0x4b8 - 0x45c];
    BulletDrawRecordView *nextDraw;
};

struct BulletDrawManagerView
{
    unsigned char unknown000[0x14];
    BulletDrawRecordView *layers[6];

    int DrawLayer(int layer);
};

typedef char BulletDrawVmAngle[(offsetof(BulletDrawRecordView, animationAngle) == 0x34) ? 1 : -1];
typedef char BulletDrawVmPosition[(offsetof(BulletDrawRecordView, drawPosition) == 0x3e4) ? 1 : -1];
typedef char BulletDrawVmFlags[(offsetof(BulletDrawRecordView, animationFlags) == 0x40c) ? 1 : -1];
typedef char BulletDrawPosition[(offsetof(BulletDrawRecordView, position) == 0x43c) ? 1 : -1];
typedef char BulletDrawAngle[(offsetof(BulletDrawRecordView, angle) == 0x458) ? 1 : -1];
typedef char BulletDrawNext[(offsetof(BulletDrawRecordView, nextDraw) == 0x4b8) ? 1 : -1];
typedef char BulletDrawLayers[(offsetof(BulletDrawManagerView, layers) == 0x14) ? 1 : -1];
