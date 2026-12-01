#include "BulletViewport.hpp"

// 0x408820: allow the top of the rectangle to reach y = -64.
int BulletViewportPoint::IsOutsideExtendedArea(float width, float height) const
{
    if (x + width * 0.5 <= -192.0 || x - width * 0.5 >= 192.0 ||
        y + height * 0.5 <= -64.0 || y - height * 0.5 >= 448.0)
        return 1;
    return 0;
}

// 0x408890: the same full-extent test with the playfield top at y = 0.
int BulletViewportPoint::IsOutsidePlayfield(float width, float height) const
{
    if (x + width * 0.5 <= -192.0 || x - width * 0.5 >= 192.0 ||
        y + height * 0.5 <= 0.0 || y - height * 0.5 >= 448.0)
        return 1;
    return 0;
}
