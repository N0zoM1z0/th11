#include "PbgResFileRuntime.hpp"
#include "PbgResourceSession.hpp"

// Open the next physical resource-session slot, publishing its count only
// after a successful open. The session and lookup records share a 16-byte
// stride; their complete original nominal types remain unproved.
unsigned char __fastcall RegisterRetainedPbgFile(const char *filename)
{
    PbgResourceSessionView *sessions = reinterpret_cast<PbgResourceSessionView *>(g_PbgResFileEntries);
    if (OpenPbgFileSession(&sessions[g_PbgResFileCount], filename))
    {
        ++g_PbgResFileCount;
        return 1;
    }
    return 0;
}
