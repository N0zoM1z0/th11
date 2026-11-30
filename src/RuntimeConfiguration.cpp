#include "RuntimeConfiguration.hpp"
#include "ReplayHeaderStorageInitialization.hpp"
#include "ResourceFile.hpp"
#include "WholeFile.hpp"
#include "ErrorLog.hpp"
#include <stdlib.h>
#include <string.h>

extern const char g_RuntimeConfigurationFilename[];
extern const char g_RuntimeConfigurationMissing[];
extern const char g_RuntimeConfigurationInvalid[];
extern const char g_RuntimeConfigurationNoFog[];
extern const char g_RuntimeConfiguration16Bit[];
extern const char g_RuntimeConfigurationWindowed[];
extern const char g_RuntimeConfigurationReference[];
extern const char g_RuntimeConfigurationNoInput[];
extern const char g_RuntimeConfigurationPreloadMusic[];
extern const char g_RuntimeConfigurationNoVsync[];
extern const char g_RuntimeConfigurationNoFontDetection[];
extern const char g_RuntimeConfigurationWriteError[];
extern const char g_RuntimeConfigurationWriteAdvice[];

namespace
{
struct RuntimeConfigurationView
{
    unsigned char unknown000[0x114];
    int windowed;
    unsigned char unknown118[0x1c8 - 0x118];
    ReplayHeaderStorageView settings;
    unsigned char unknown204[0x57c - 0x204];
    int noVsync;
};

inline RuntimeConfigurationView &Configuration(MainRuntimeView *self)
{
    return *reinterpret_cast<RuntimeConfigurationView *>(self);
}
}

// 0x429EB0: load the 60-byte configuration, validate it and write it back.
int __stdcall LoadRuntimeConfiguration(MainRuntimeView *self)
{
    ReplayHeaderStorageView &settings = Configuration(&g_MainRuntime).settings;
    InitializeReplayHeaderStorage(&settings);
    unsigned int size;
    unsigned char *data = LoadResourceFile(g_RuntimeConfigurationFilename, &size, 1);
    if (!data)
    {
        AppendLog(&g_RuntimeLog.buffer, g_RuntimeConfigurationMissing);
        goto reset_settings;
    }
    memcpy(&settings, data, sizeof(settings));
    free(data);
    if (settings.byte01a < 2 && settings.byte01b < 3 && settings.byte01c < 2 &&
        settings.byte01d < 4 && settings.byte01e < 3 && settings.byte01f < 3 &&
        settings.version == 0x110003 && size == sizeof(settings))
    {
        g_ReplayHeaderStorageDefaults = settings.defaults;
    }
    else
    {
        AppendLog(&g_RuntimeLog.buffer, g_RuntimeConfigurationInvalid);
reset_settings:
        InitializeReplayHeaderStorage(&settings);
    }

    RuntimeConfigurationView &runtime = Configuration(self);
    runtime.noVsync = 0;
    if (runtime.settings.flags & 4) AppendLog(&g_RuntimeLog.buffer, g_RuntimeConfigurationNoFog);
    if (runtime.settings.flags & 1) AppendLog(&g_RuntimeLog.buffer, g_RuntimeConfiguration16Bit);
    if (runtime.windowed) AppendLog(&g_RuntimeLog.buffer, g_RuntimeConfigurationWindowed);
    if (runtime.settings.flags & 2) AppendLog(&g_RuntimeLog.buffer, g_RuntimeConfigurationReference);
    if (runtime.settings.flags & 8) AppendLog(&g_RuntimeLog.buffer, g_RuntimeConfigurationNoInput);
    if (runtime.settings.flags & 0x10) AppendLog(&g_RuntimeLog.buffer, g_RuntimeConfigurationPreloadMusic);
    if (runtime.settings.flags & 0x20)
    {
        AppendLog(&g_RuntimeLog.buffer, g_RuntimeConfigurationNoVsync);
        Configuration(&g_MainRuntime).noVsync = 1;
    }
    if (runtime.settings.flags & 0x40) AppendLog(&g_RuntimeLog.buffer, g_RuntimeConfigurationNoFontDetection);
    if (WriteWholeFile(g_RuntimeConfigurationFilename, &settings, sizeof(settings)))
    {
        AppendErrorLog(&g_RuntimeLog, g_RuntimeConfigurationWriteError, g_RuntimeConfigurationFilename);
        AppendErrorLog(&g_RuntimeLog, g_RuntimeConfigurationWriteAdvice);
        return -1;
    }
    return 0;
}
