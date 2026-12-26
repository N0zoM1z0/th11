#include "../src/AngleMath.hpp"

// /GL copy of src/AngleMath.cpp with literal constants. The named internal
// constants there absorb the caller's pi literal, which then has no MAP symbol
// for the linked comparison to bind.
float __stdcall NormalizeAngle(float angle)
{
    int corrections = 0;
    while (angle > static_cast<double>(3.14159265358979323846f))
    {
        angle = static_cast<float>(angle - static_cast<double>(6.28318530717958647692f));
        if (corrections++ > 32)
            break;
    }
    while (angle < -static_cast<double>(3.14159265358979323846f))
    {
        angle = static_cast<float>(angle + static_cast<double>(6.28318530717958647692f));
        if (corrections++ > 32)
            break;
    }
    return angle;
}

float __stdcall AddAngles(float angle, float offset)
{
    angle += offset;
    int corrections = 0;
    while (angle > static_cast<double>(3.14159265358979323846f))
    {
        angle = static_cast<float>(angle - static_cast<double>(6.28318530717958647692f));
        if (corrections++ > 32)
            break;
    }
    while (angle < -static_cast<double>(3.14159265358979323846f))
    {
        angle = static_cast<float>(angle + static_cast<double>(6.28318530717958647692f));
        if (corrections++ > 32)
            break;
    }
    return angle;
}
