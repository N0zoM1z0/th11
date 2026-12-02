#pragma once
#include "MainRuntime.hpp"
#include "Camera.hpp"

struct RuntimeStartupVector : CameraVector
{
    RuntimeStartupVector(float x, float y, float z)
    { this->x = x; this->y = y; this->z = z; }
};

// Physical receiver prefix; complete runtime ownership remains open.
struct RuntimeCameraStartupView
{
    unsigned char unknown000[0x590];
    unsigned int flags;
    void InitializeCameras();
};
// Observed 0x118-byte camera stride, sharing PerspectiveCameraView fields.
struct RuntimeStartupCamera
{
    RuntimeStartupVector position, targetOffset, up;
    unsigned char unknown024[12];
    CameraVector right;
    RuntimeStartupVector eyeOffset;
    float fieldOfView;
    D3DMATRIX view, projection;
    D3DVIEWPORT9 viewport;
    int mode;
    float offsetX, offsetY;
    unsigned char unknown0f0[0x28];
};
typedef char StartupCameraSize[(sizeof(RuntimeStartupCamera) == 0x118) ? 1 : -1];
