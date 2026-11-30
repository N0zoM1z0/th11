#include "RuntimeInputInitialization.hpp"
#include "LogBuffer.hpp"

extern "C" int __stdcall RuntimeInputProbe(MainRuntimeView *self,
    const RuntimeInputDeviceInstanceView *instance, const RuntimeInputObjectInstanceView *object, void *context,
    LogBufferView *log, const char *format)
{
    int result = InitializeRuntimeInput(self);
    result += GetRuntimeInput(self) != 0;
    RuntimeInputInterface **slot = RuntimeInputSlot(self);
    result += EnumerateRuntimeJoystick(instance, context);
    result += ConfigureRuntimeInputAxis(object, context);
    ReleaseRuntimeInput(self);
    RefreshRuntimeInput();
    ReinitializeRuntimeInput();
    result += *slot != 0;
    ClearRuntimeInputReference(self);
    return result + (AppendLog(log, format) != 0);
}
