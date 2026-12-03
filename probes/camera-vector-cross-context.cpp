#include "Camera.hpp"

CameraVector *__stdcall CrossCameraVectors(CameraVector *output,
    const CameraVector *left, const CameraVector *right);

extern "C" CameraVector *__stdcall CrossCameraVectorsProbe(CameraVector *output,
    const CameraVector *left, const CameraVector *right)
{
    return CrossCameraVectors(output, left, right);
}
