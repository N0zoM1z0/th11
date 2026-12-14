#include "PbgResourceSession.hpp"
unsigned char __fastcall RegisterRetainedPbgFile(const char *filename);
extern "C" unsigned int __stdcall RetainedPbgRegistrationProbe(const char *filename,
    PbgResourceSessionView *session, int operation)
{
    if (operation) return OpenPbgFileSession(session, filename);
    return RegisterRetainedPbgFile(filename);
}
