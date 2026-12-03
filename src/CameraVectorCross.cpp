#include "Camera.hpp"

// 0x42B680: compute into a temporary so output can alias either input.
CameraVector *__stdcall CrossCameraVectors(CameraVector *output,
    const CameraVector *left, const CameraVector *right)
{
    CameraVector result;
    result.x = left->y * right->z - left->z * right->y;
    result.y = left->z * right->x - left->x * right->z;
    result.z = right->y * left->x - right->x * left->y;
    *output = result;
    return output;
}
