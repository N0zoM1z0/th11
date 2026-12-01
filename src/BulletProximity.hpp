#pragma once
#include "BulletUpdate.hpp"

int __stdcall CountNearbyBulletWeight(const BulletUpdateManagerView *self,
    const CameraVector *point, float radius);
