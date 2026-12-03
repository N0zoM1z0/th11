#include "ErrorLog.hpp"
#include <windows.h>
#include <MMSystem.h>

extern JOYCAPSA g_LegacyJoystickCapabilities;
extern const char g_LegacyJoystickUnavailable[];

int __cdecl InitializeLegacyRuntimeJoystick()
{
    JOYINFOEX info;
    info.dwSize = sizeof(info);
    info.dwFlags = JOY_RETURNALL;
    if (joyGetPosEx(JOYSTICKID1, &info) != JOYERR_NOERROR &&
        joyGetPosEx(JOYSTICKID2, &info) != JOYERR_NOERROR)
    {
        AppendLog(&g_RuntimeLog.buffer, g_LegacyJoystickUnavailable);
        return 1;
    }

    joyGetDevCapsA(JOYSTICKID1, &g_LegacyJoystickCapabilities, sizeof(g_LegacyJoystickCapabilities));
    return 0;
}
