#include "BulletProximity.hpp"
extern "C" int __stdcall BulletProximityProbe(const BulletUpdateManagerView *self, const CameraVector *point, float radius)
{
    return CountNearbyBulletWeight(self, point, radius);
}
