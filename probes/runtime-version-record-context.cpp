#include "MainRuntime.hpp"
int __stdcall CheckRuntimeVersionRecord(MainRuntimeView *runtime,
    const char *name, int major, int minor);
extern "C" int __stdcall RuntimeVersionRecordProbe(MainRuntimeView *runtime,
    const char *name, int major, int minor)
{
    return CheckRuntimeVersionRecord(runtime, name, major, minor);
}
