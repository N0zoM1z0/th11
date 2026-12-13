#include <windows.h>
#include <string.h>

// Compact version code used by the runtime's Windows platform checks.
int __cdecl ReadRuntimeWindowsVersion()
{
    OSVERSIONINFOA version;
    memset(&version, 0, sizeof(version));
    version.dwOSVersionInfoSize = sizeof(version);
    GetVersionExA(&version);

    switch (version.dwPlatformId)
    {
    case VER_PLATFORM_WIN32s:
        return 31;
    case VER_PLATFORM_WIN32_WINDOWS:
        if (version.dwMajorVersion == 4)
            return version.dwMinorVersion ? 98 : 95;
        return version.dwMajorVersion * 100 + version.dwMinorVersion;
    case VER_PLATFORM_WIN32_NT:
        if (version.dwMajorVersion == 5)
            return 2000;
        return (version.dwMajorVersion * 100 + version.dwMinorVersion) * 10;
    default:
        return -1;
    }
}
