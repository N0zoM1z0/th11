#include "RuntimeVersionData.hpp"
#include "MainRuntime.hpp"
#include "Archive.hpp"
#include "PbgResourceSession.hpp"
#include "ResourceFile.hpp"
#include "ErrorLog.hpp"
#include <stdio.h>

extern const char g_RuntimeArchiveFilename[], g_RuntimeVersionFilenameFormat[];
extern const char g_RuntimeVersionMismatchError[], g_RuntimeArchiveMissingError[];
namespace
{
struct RuntimeVersionDataView
{
    unsigned char unknown000[0x9a0];
    unsigned int size;
    unsigned char *data;
};
}
int __cdecl LoadRuntimeVersionData()
{
    RuntimeVersionDataView &state = *reinterpret_cast<RuntimeVersionDataView *>(&g_MainRuntime);
    if (OpenPbgFileSession(reinterpret_cast<PbgResourceSessionView *>(&g_GameArchive), g_RuntimeArchiveFilename))
    {
        char filename[128];
        unsigned int size;
        sprintf(filename, g_RuntimeVersionFilenameFormat, 0x100, 'a');
        state.data = LoadResourceFile(filename, &size, 0);
        state.size = size;
        if (!state.data)
            AppendErrorLog(&g_RuntimeLog, g_RuntimeVersionMismatchError);
        else return 0;
    }
    else AppendErrorLog(&g_RuntimeLog, g_RuntimeArchiveMissingError);
    return -1;
}
