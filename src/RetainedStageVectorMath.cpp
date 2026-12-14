#include "Camera.hpp"

void __stdcall SetRetainedStageVector(CameraVector *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

void __stdcall SubtractRetainedStageVector(const CameraVector *left,
    const CameraVector *right, CameraVector *out)
{
    out->x = left->x - right->x;
    out->y = left->y - right->y;
    out->z = left->z - right->z;
}

void __stdcall AddRetainedStageVectorInPlace(CameraVector *out, const CameraVector *other)
{
    const volatile CameraVector *operand = other;
    out->x = operand->x + out->x;
    out->y = operand->y + out->y;
    out->z = operand->z + out->z;
}

void __stdcall ScaleRetainedStageVector(const CameraVector *source, CameraVector *out, float scale)
{
    out->x = source->x * scale;
    out->y = source->y * scale;
    out->z = source->z * scale;
}

void __stdcall ScaleRetainedStageVectorInPlace(CameraVector *out, float scale)
{
    out->x *= scale;
    out->y *= scale;
    out->z *= scale;
}
