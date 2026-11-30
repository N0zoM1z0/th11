#include "RuntimeConfiguration.hpp"
#include "ResourceFile.hpp"
#include "WholeFile.hpp"
#include "ErrorLog.hpp"
#include "ReplayHeaderStorageInitialization.hpp"

extern "C" int __stdcall RuntimeConfigurationProbe(MainRuntimeView *self,
    const char *filename, void *buffer, unsigned int size, unsigned int *readSize, int disk,
    ReplayHeaderStorageView *settings, LogBufferView *log, ErrorLogBufferView *errors, const char *format)
{
    InitializeReplayHeaderStorage(settings);
    LoadResourceFile(filename, readSize, disk);
    WriteWholeFile(filename, buffer, size);
    AppendLog(log, format);
    AppendErrorLog(errors, format);
    return LoadRuntimeConfiguration(self);
}
