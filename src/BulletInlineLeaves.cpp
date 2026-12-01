#include "BulletInlineLeaves.hpp"

void __stdcall ClearBulletVmBlendMode(AnimationVmView *vm)
{
    vm->flags.value &= ~0x70u;
}

void __stdcall SetBulletVmAdditiveBlend(AnimationVmView *vm)
{
    vm->flags.value = (vm->flags.value & ~0x60u) | 0x10;
}

void __stdcall SignalBulletVmEvent2(AnimationVmView *vm)
{
    vm->event = 2;
}

void __stdcall SubtractBulletVector(CameraVector *left, const CameraVector *right)
{
    left->x -= right->x;
    left->y -= right->y;
    left->z -= right->z;
}

float __stdcall BulletPlaneDistanceSquared(const CameraVector *left, const CameraVector *right)
{
    float squared = (left->x - right->x) * (left->x - right->x) +
        (left->y - right->y) * (left->y - right->y);
    return squared;
}
