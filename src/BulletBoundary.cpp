#include "BulletBoundary.hpp"
#include "AngleMath.hpp"

// 0x40A7F0 / 0x40A850: reflect across the two vertical playfield edges.
int BulletBoundaryView::ReflectLeft()
{
    if (x < -192.0f)
    {
        angle = AddAngles(static_cast<float>(-angle -
            static_cast<double>(3.1415927f)), 0.0f);
        x = static_cast<float>(-384.0 - x);
        return 1;
    }
    return 0;
}

int BulletBoundaryView::ReflectRight()
{
    if (x >= 192.0f)
    {
        angle = AddAngles(static_cast<float>(-angle -
            static_cast<double>(3.1415927f)), 0.0f);
        x = static_cast<float>(384.0 - x);
        return 1;
    }
    return 0;
}

// 0x40A8F0: preserve the two additions around the bottom edge.
int BulletBoundaryView::ReflectBottom()
{
    if (y >= 448.0)
    {
        angle = -angle;
        y = static_cast<float>((448.0 - y) + 448.0);
        return 1;
    }
    return 0;
}
