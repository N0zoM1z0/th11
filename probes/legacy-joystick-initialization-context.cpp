#include "LogBuffer.hpp"

int __cdecl InitializeLegacyRuntimeJoystick();

// A second logging call keeps the receiver and vararg inputs independent.
extern "C" int __stdcall LegacyJoystickInitializationProbe(LogBufferView *log,
    const char *format, int value)
{
    if (log)
        AppendLog(log, format, value);
    return InitializeLegacyRuntimeJoystick();
}
