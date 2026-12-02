// Non-runnable context; retain an independent runtime receiver.
#include "RuntimeCameraStartup.hpp"

extern "C" int __stdcall RuntimeCameraStartupProbe(RuntimeCameraStartupView *self)
{
    self->InitializeCameras();
    return 0;
}
