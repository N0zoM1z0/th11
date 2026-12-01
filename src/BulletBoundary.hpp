#pragma once
#include <stddef.h>

struct BulletBoundaryView
{
    unsigned char unknown000[0x43c];
    float x, y;
    unsigned char unknown444[0x458 - 0x444];
    float angle;

    int ReflectLeft();
    int ReflectRight();
    int ReflectBottom();
};

typedef char BulletBoundaryX[(offsetof(BulletBoundaryView, x) == 0x43c) ? 1 : -1];
typedef char BulletBoundaryY[(offsetof(BulletBoundaryView, y) == 0x440) ? 1 : -1];
typedef char BulletBoundaryAngle[(offsetof(BulletBoundaryView, angle) == 0x458) ? 1 : -1];
