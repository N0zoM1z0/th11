// Non-runnable context; retain independent session and resource inputs.
#include "RuntimeVersionData.hpp"
#include "PbgResourceSession.hpp"
#include "ResourceFile.hpp"

extern "C" int __stdcall RuntimeVersionDataProbe(int kind,
    PbgResourceSessionView *session, const char *filename,
    unsigned int *size, int mode)
{
    if (kind == 0) return LoadRuntimeVersionData();
    if (kind == 1) return OpenPbgFileSession(session, filename);
    return reinterpret_cast<int>(LoadResourceFile(filename, size, mode));
}
