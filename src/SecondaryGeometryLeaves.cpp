#include "SecondaryGeometryLeaves.hpp"
#include <math.h>
#pragma intrinsic(sqrt, atan2, fabs)

float SecondaryPointGeometryView::DistanceTo(const SecondaryVector2 *other) const
{
    __declspec(align(8)) float squared =
        (x - other->x) * (x - other->x) + (y - other->y) * (y - other->y);
    __declspec(align(8)) float rounded = static_cast<float>(sqrt(static_cast<double>(squared)));
    return rounded;
}

float SecondaryPointGeometryView::Angle() const
{
    __declspec(align(8)) float rounded =
        static_cast<float>(atan2(static_cast<double>(y), static_cast<double>(x)));
    return rounded;
}

float SecondaryMotionGeometryView::VelocityAngle() const
{
    __declspec(align(8)) float rounded = static_cast<float>(
        atan2(static_cast<double>(velocity.y), static_cast<double>(velocity.x)));
    return rounded;
}

float __cdecl SecondaryFloatAbsolute(float value)
{
    __declspec(align(8)) float rounded = static_cast<float>(fabs(static_cast<double>(value)));
    return rounded;
}
