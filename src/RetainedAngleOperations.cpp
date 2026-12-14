#include "AngleMath.hpp"

float *__stdcall SetRetainedNormalizedAngle(float *value, float angle)
{
    *value = NormalizeAngle(angle);
    return value;
}

float *__stdcall SubtractRetainedNormalizedAngle(float *value, float offset)
{
    offset = *value - offset;
    *value = NormalizeAngle(offset);
    return value;
}

float *__stdcall AddRetainedNormalizedAngle(float *value, float offset)
{
    offset = *value + offset;
    *value = NormalizeAngle(offset);
    return value;
}

float *__stdcall SetRetainedNormalizedAngleCopy(float *value, float angle)
{
    *value = NormalizeAngle(angle);
    return value;
}
