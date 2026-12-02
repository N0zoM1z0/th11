#include "RuntimeCameraStartup.hpp"
namespace
{
struct RuntimeStartupCameras
{
    unsigned char unknown000[0x204];
    RuntimeStartupCamera cameras[3];
};
inline RuntimeStartupCamera &Camera(int index)
{
    return reinterpret_cast<RuntimeStartupCameras *>(&g_MainRuntime)->cameras[index];
}
}
void RuntimeCameraStartupView::InitializeCameras()
{
    Camera(1).position = RuntimeStartupVector(0.0f, 0.0f, 0.0f);
    Camera(1).targetOffset = RuntimeStartupVector(0.0f, 0.0f, 0.0f);
    Camera(1).up = RuntimeStartupVector(0.0f, 1.0f, 0.0f);
    Camera(1).fieldOfView = 0.5235987901687622f;
    Camera(1).viewport.X = 0;
    Camera(1).viewport.Y = 0;
    Camera(1).viewport.Width = 640;
    Camera(1).viewport.Height = 480;
    Camera(1).viewport.MinZ = 0.0f;
    Camera(1).viewport.MaxZ = 1.0f;
    Camera(1).mode = 1;
    Camera(1).eyeOffset = RuntimeStartupVector(0.0f, 0.0f, 0.0f);
    Camera(0).position = RuntimeStartupVector(0.0f, 0.0f, 1000.0f);
    Camera(0).targetOffset = RuntimeStartupVector(0.0f, 0.0f, 0.0f);
    Camera(0).up = RuntimeStartupVector(0.0f, 1.0f, 0.0f);
    Camera(0).fieldOfView = 0.5235987901687622f;
    Camera(0).viewport.MinZ = 0.0f;
    Camera(0).viewport.MaxZ = 1.0f;
    Camera(0).mode = 0;
    Camera(0).eyeOffset = RuntimeStartupVector(0.0f, 0.0f, 0.0f);
    if (flags & 0x4000)
    {
        Camera(0).viewport.X = 32;
        Camera(0).viewport.Y = 16;
        Camera(0).viewport.Width = 384;
        Camera(0).viewport.Height = 448;
    }
    else
    {
        Camera(0).viewport.X = 0;
        Camera(0).viewport.Y = 0;
        Camera(0).viewport.Width = 640;
        Camera(0).viewport.Height = 480;
    }
    Camera(2).position = RuntimeStartupVector(0.0f, 0.0f, 1000.0f);
    Camera(2).targetOffset = RuntimeStartupVector(0.0f, 0.0f, 0.0f);
    Camera(2).up = RuntimeStartupVector(0.0f, 1.0f, 0.0f);
    Camera(2).fieldOfView = 0.5235987901687622f;
    Camera(2).viewport.MinZ = 0.0f;
    Camera(2).viewport.MaxZ = 1.0f;
    Camera(2).mode = 0;
    Camera(2).eyeOffset = RuntimeStartupVector(0.0f, 0.0f, 0.0f);
    if (flags & 0x4000)
    {
        Camera(2).viewport.X = 13;
        Camera(2).viewport.Y = 0;
        Camera(2).viewport.Width = 422;
        Camera(2).viewport.Height = 480;
    }
    else
    {
        Camera(2).viewport.X = 0;
        Camera(2).viewport.Y = 0;
        Camera(2).viewport.Width = 512;
        Camera(2).viewport.Height = 512;
    }
}
