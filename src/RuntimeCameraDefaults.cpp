#include "RuntimeCameraStartup.hpp"

namespace
{
struct RuntimeDefaultCameras
{
    unsigned char unknown000[0x204];
    RuntimeStartupCamera cameras[3];
};
}

// 0x42AE10: full-screen defaults independent of the startup viewport flags.
void __cdecl SetRuntimeCameraDefaults()
{
    RuntimeStartupCamera *cameras =
        reinterpret_cast<RuntimeDefaultCameras *>(&g_MainRuntime)->cameras;
    RuntimeStartupCamera &screen = cameras[1];
    screen.position = RuntimeStartupVector(0.0f, 0.0f, 0.0f);
    screen.targetOffset = RuntimeStartupVector(0.0f, 0.0f, 0.0f);
    screen.up = RuntimeStartupVector(0.0f, 1.0f, 0.0f);
    screen.fieldOfView = 0.5235987901687622f;
    screen.viewport.X = 0;
    screen.viewport.Y = 0;
    screen.viewport.Width = 640;
    screen.viewport.Height = 480;
    screen.viewport.MinZ = 0.0f;
    screen.viewport.MaxZ = 1.0f;
    screen.mode = 1;
    screen.eyeOffset = RuntimeStartupVector(0.0f, 0.0f, 0.0f);

    RuntimeStartupCamera &primary = cameras[0];
    primary.position = RuntimeStartupVector(0.0f, 0.0f, 1000.0f);
    primary.targetOffset = RuntimeStartupVector(0.0f, 0.0f, 0.0f);
    primary.up = RuntimeStartupVector(0.0f, 1.0f, 0.0f);
    primary.fieldOfView = 0.5235987901687622f;
    primary.viewport.X = 0;
    primary.viewport.Y = 0;
    primary.viewport.Width = 640;
    primary.viewport.Height = 480;
    primary.viewport.MinZ = 0.0f;
    primary.viewport.MaxZ = 1.0f;
    primary.mode = 0;
    primary.eyeOffset = RuntimeStartupVector(0.0f, 0.0f, 0.0f);

    RuntimeStartupCamera &secondary = cameras[2];
    secondary.position = RuntimeStartupVector(0.0f, 0.0f, 1000.0f);
    secondary.targetOffset = RuntimeStartupVector(0.0f, 0.0f, 0.0f);
    secondary.up = RuntimeStartupVector(0.0f, 1.0f, 0.0f);
    secondary.fieldOfView = 0.5235987901687622f;
    secondary.viewport.X = 0;
    secondary.viewport.Y = 0;
    secondary.viewport.Width = 640;
    secondary.viewport.Height = 480;
    secondary.viewport.MinZ = 0.0f;
    secondary.viewport.MaxZ = 1.0f;
    secondary.mode = 0;
    secondary.eyeOffset = RuntimeStartupVector(0.0f, 0.0f, 0.0f);
}
