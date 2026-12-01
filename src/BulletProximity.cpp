#include "BulletProximity.hpp"

namespace
{
struct BulletProximitySpriteView
{
    unsigned char unknown000[0x38];
    float width;
};
__forceinline float SquaredDistance(const CameraVector &point, const CameraVector &corner)
{
    float squared = (point.x - corner.x) * (point.x - corner.x) +
        (point.y - corner.y) * (point.y - corner.y);
    return squared;
}
}

int __stdcall CountNearbyBulletWeight(const BulletUpdateManagerView *self,
    const CameraVector *point, float radius)
{
    radius *= radius;
    int count = 0;
    for (int i = 0; i < 2000; ++i)
    {
        const BulletUpdateRecordView &bullet = self->records[i];
        if (!bullet.state || bullet.state == 3) continue;
        // Preserve two corners before moving the other two by the full height.
        CameraVector leftCorner, rightCorner, topLeft, bottomRight;
        leftCorner.x = bullet.position.x - bullet.width * 0.5;
        leftCorner.y = bullet.position.y - bullet.height * 0.5;
        topLeft.x = leftCorner.x;
        topLeft.y = leftCorner.y;
        rightCorner.x = bullet.position.x + bullet.width * 0.5;
        rightCorner.y = bullet.position.y + bullet.height * 0.5;
        bottomRight.x = rightCorner.x;
        bottomRight.y = rightCorner.y;
        leftCorner.y += bullet.height;
        rightCorner.y -= bullet.height;
        if (SquaredDistance(*point, topLeft) > radius &&
            SquaredDistance(*point, leftCorner) > radius &&
            SquaredDistance(*point, bottomRight) > radius &&
            SquaredDistance(*point, rightCorner) > radius) continue;
        const BulletProximitySpriteView *sprite =
            reinterpret_cast<const BulletProximitySpriteView *>(bullet.animation.unknown3ac);
        if (!sprite) continue;
        if (sprite->width <= 8.0f) ++count;
        else if (sprite->width <= 16.0f) ++count;
        else if (sprite->width <= 32.0f) count += 4;
        else if (sprite->width <= 64.0f) count += 10;
    }
    return count;
}
